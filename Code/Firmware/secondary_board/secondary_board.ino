#include <ArduinoBLE.h>
#include "secondary_board.h"

void setup() {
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

  BLE.setLocalName("SplitKB_Right");
  BLE.setDeviceName("SplitKB_Right");
  BLE.setAdvertisedService(splitService);

  splitService.addCharacteristic(matrixChar);
  BLE.addService(splitService);

  uint32_t initialVal = 0;
  matrixChar.writeValue((uint8_t*)&initialVal, sizeof(initialVal));

  BLE.advertise();
}

void loop() {
  BLE.poll();
  updateDebouncedMatrix();

  BLEDevice central = BLE.central();
  if (central && central.connected()) {
    if (debouncedMatrix != lastSentMatrix) {
      matrixChar.writeValue((uint8_t*)&debouncedMatrix, sizeof(debouncedMatrix));
      lastSentMatrix = debouncedMatrix;
    }
  } else {
    // Force a fresh state push once reconnected
    lastSentMatrix = 0xFFFFFFFF;
  }
}

uint32_t readRawMatrix() {
  uint32_t state = 0;
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    digitalWrite(ROWS[r], LOW);
    delayMicroseconds(10);

    for (uint8_t c = 0; c < NUM_COLS; c++) {
      if (digitalRead(COLUMNS[c]) == LOW) {
        uint8_t bitIndex = r * NUM_COLS + c;
        state |= (1UL << bitIndex);
      }
    }
    digitalWrite(ROWS[r], HIGH);
  }
  return state;
}

void updateDebouncedMatrix() {
  uint32_t currentRaw = readRawMatrix();
  unsigned long now = millis();

  for (uint8_t i = 0; i < NUM_ROWS * NUM_COLS; i++) {
    bool currentBit = (currentRaw >> i) & 1UL;
    bool prevRawBit = (rawMatrix >> i) & 1UL;

    if (currentBit != prevRawBit) {
      lastDebounceTime[i] = now;
    }

    if ((now - lastDebounceTime[i]) >= DEBOUNCE_MS) {
      if (currentBit) {
        debouncedMatrix |= (1UL << i);
      } else {
        debouncedMatrix &= ~(1UL << i);
      }
    }
  }
  rawMatrix = currentRaw;
}