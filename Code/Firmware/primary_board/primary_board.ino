#include <ArduinoBLE.h>
#include "primary_board.h"



void setup() {
  Serial.begin(115200);

  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    pinMode(ROWS[r], OUTPUT);
    digitalWrite(ROWS[r], HIGH);
  }
  for (uint8_t c = 0; c < NUM_COLS; c++) {
    pinMode(COLUMNS[c], INPUT_PULLUP);
  }

  if (!BLE.begin()) {
    while (1);
  }

  // https://docs.arduino.cc/libraries/arduinoble/#BLE%20class
  BLE.setLocalName("SplitKB_Left");
  BLE.setDeviceName("SplitKB_Left");
  BLE.setAppearance(0x03C1);
  BLE.setConnectionInterval(0x0006, 0x000C); // 7.5ms - 15ms

  // this is needed for windows and macos support! finally found the solution lol
  uint8_t pnpId[7] = { 0x02, 0x41, 0x23, 0x5A, 0x00, 0x00, 0x01 };
  pnpIdChar.writeValue(pnpId, 7);
  devInfoService.addCharacteristic(pnpIdChar);
  BLE.addService(devInfoService);


  uint8_t hidInfo[4] = { 0x11, 0x01, 0x00, 0x02 };
  uint8_t protoMode = 0x01;
  uint8_t emptyInput[8] = { 0 };
  uint8_t emptyOutput = 0;

  hidInfoChar.writeValue(hidInfo, 4);
  reportMapChar.writeValue(REPORT_MAP, sizeof(REPORT_MAP));
  protocolModeChar.writeValue(&protoMode, 1);

  inputReportChar.addDescriptor(inputRefDesc);
  inputReportChar.writeValue(emptyInput, 8);

  outputReportChar.addDescriptor(outputRefDesc);
  outputReportChar.writeValue(&emptyOutput, 1);

  hidService.addCharacteristic(hidInfoChar);
  hidService.addCharacteristic(reportMapChar);
  hidService.addCharacteristic(hidControlChar);
  hidService.addCharacteristic(protocolModeChar);
  hidService.addCharacteristic(inputReportChar);
  hidService.addCharacteristic(outputReportChar);
  BLE.addService(hidService);

  // uncomment for battery support ( no battery yet :( ) and battary section in .h
  // batteryLevelChar.writeValue(100);
  // batteryService.addCharacteristic(batteryLevelChar);
  // BLE.addService(batteryService);

  BLE.setAdvertisedService(hidService);
  BLE.advertise();
  Serial.println("Advertising SplitKB_Left...");
}

void loop() {
  BLE.poll();
  handleRightHalfConnection();
  updateLeftDebounced();
  processAndSendHidReport();
}

uint32_t readLeftRaw() {
  uint32_t state = 0;
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    digitalWrite(ROWS[r], LOW);
    delayMicroseconds(10);

    for (uint8_t c = 0; c < NUM_COLS; c++) {
      if (digitalRead(COLUMNS[c]) == LOW) {
        state |= (1UL << (r * NUM_COLS + c));
      }
    }
    digitalWrite(ROWS[r], HIGH);
  }
  return state;
}

void updateLeftDebounced() {
  uint32_t currentRaw = readLeftRaw();
  unsigned long now = millis();

  for (uint8_t i = 0; i < NUM_ROWS * NUM_COLS; i++) {
    bool currentBit = (currentRaw >> i) & 1UL;
    bool prevRawBit = (leftRaw >> i) & 1UL;

    if (currentBit != prevRawBit) {
      lastDebounceTime[i] = now;
    }

    if ((now - lastDebounceTime[i]) >= DEBOUNCE_MS) {
      if (currentBit) {
        leftDebounced |= (1UL << i);
      } else {
        leftDebounced &= ~(1UL << i);
      }
    }
  }
  leftRaw = currentRaw;
}

void handleRightHalfConnection() {
  if (rightPeripheral && rightPeripheral.connected()) {
    if (isScanning) {
      BLE.stopScan();
      isScanning = false;
    }
    if (rightMatrixChar && rightMatrixChar.valueUpdated()) {
      uint32_t incoming = 0;
      rightMatrixChar.readValue((uint8_t*)&incoming, sizeof(incoming));
      rightDebounced = incoming;
    }
    return;
  }

  rightDebounced = 0;

  // Time-slice scanning so incoming Host PC pairing requests are not starved
  unsigned long elapsed = millis() - scanCycleStart;
  if (elapsed >= SCAN_PERIOD_MS) {
    scanCycleStart = millis();
    elapsed = 0;
  }

  if (elapsed < SCAN_ACTIVE_MS) {
    if (!isScanning) {
      BLE.scanForUuid(SPLIT_SERVICE_UUID);
      isScanning = true;
    }
    BLEDevice candidate = BLE.available();
    if (candidate && candidate.advertisedServiceUuid() == SPLIT_SERVICE_UUID) {
      BLE.stopScan();
      isScanning = false;
      Serial.println("Found Right Half, connecting...");

      if (candidate.connect()) {
        if (candidate.discoverAttributes()) {
          BLECharacteristic ch = candidate.characteristic(SPLIT_CHAR_UUID);
          if (ch && ch.canSubscribe()) {
            ch.subscribe();
            rightPeripheral = candidate;
            rightMatrixChar = ch;
            Serial.println("Right Half connected and subscribed.");
            return;
          }
        }
        candidate.disconnect();
      }
    }
  } else if (isScanning) {
    BLE.stopScan();
    isScanning = false;
  }
}

void processAndSendHidReport() {
  BLEDevice host = BLE.central();
  bool hostConnected = (host && host.connected());

  if (hostConnected && !hostWasConnected) {
    Serial.print("Host connected: ");
    Serial.println(host.address());
  } else if (!hostConnected && hostWasConnected) {
    Serial.println("Host disconnected.");
  }
  hostWasConnected = hostConnected;

  uint64_t fullMatrix = ((uint64_t)rightDebounced << 30) | (uint64_t)leftDebounced;

  uint8_t activeLayer = 0;
  for (uint8_t idx = 0; idx < 60; idx++) {
    if ((fullMatrix >> idx) & 1ULL) {
      if (KEYMAP[0][idx] == MO_1) {
        activeLayer = 1;
        break;
      }
    }
  }

  uint8_t report[8] = { 0 };
  uint8_t keySlot = 2;

  for (uint8_t idx = 0; idx < 60; idx++) {
    if ((fullMatrix >> idx) & 1ULL) {
      uint8_t kc = KEYMAP[activeLayer][idx];
      if (kc == KC_NO || kc == MO_1) continue;

      if (kc >= KC_LCTL && kc <= KC_RGUI) {
        report[0] |= (1 << (kc - KC_LCTL));
      } else if (keySlot < 8) {
        bool alreadyAdded = false;
        for (uint8_t s = 2; s < keySlot; s++) {
          if (report[s] == kc) {
            alreadyAdded = true;
            break;
          }
        }
        if (!alreadyAdded) {
          report[keySlot++] = kc;
        }
      }
    }
  }

  if (memcmp(report, lastHidReport, 8) != 0) {
    if (hostConnected) {
      inputReportChar.writeValue(report, 8);
    }
    memcpy(lastHidReport, report, 8);
  }
}