const uint8_t NUM_ROWS = 5;
const uint8_t NUM_COLS = 6;
const uint8_t ROWS[NUM_ROWS] = { 8, 9, 10, 11, 12 };
const uint8_t COLUMNS[NUM_COLS] = { 7, 6, 5, 4, 3, 2 };

// comm with other board. match.
const char* SPLIT_SERVICE_UUID = "19b10000-e8f2-537e-4f6c-d104768a1214";
const char* SPLIT_CHAR_UUID    = "19b10001-e8f2-537e-4f6c-d104768a1214";

// https://usb.org/sites/default/files/hut1_7.pdf
// start at pg 89
#define KC_NO      0x00
#define KC_ENT     0x28
#define KC_ESC     0x29
#define KC_BSPC    0x2A
#define KC_TAB     0x2B
#define KC_SPC     0x2C
#define KC_MINS    0x2D
#define KC_EQL     0x2E
#define KC_LBRC    0x2F
#define KC_RBRC    0x30
#define KC_BSLS    0x31
#define KC_SCLN    0x33
#define KC_QUOT    0x34
#define KC_GRV     0x35
#define KC_COMM    0x36
#define KC_DOT     0x37
#define KC_SLSH    0x38
#define KC_DEL     0x4C
#define KC_RGHT    0x4F
#define KC_LEFT    0x50
#define KC_DOWN    0x51
#define KC_UP      0x52

#define KC_LCTL    0xE0
#define KC_LSFT    0xE1
#define KC_LALT    0xE2
#define KC_LGUI    0xE3
#define KC_RCTL    0xE4
#define KC_RSFT    0xE5
#define KC_RALT    0xE6
#define KC_RGUI    0xE7

// this is cool lets me use another layer
#define MO_1       0xF1


// ** DO NOT LEAVE THIS UNCOMMENTED WHEN YOU FINISH IT ISTG **
const uint8_t KEYMAP[2][60] = {
  // LAYER 0: Base
  {
    // Left Half (Rows 0..4, Cols 0..5)
    KC_ESC,  0x1E/*1*/, 0x1F/*2*/, 0x20/*3*/, 0x21/*4*/, 0x22/*5*/,
    KC_TAB,  0x14/*Q*/, 0x1A/*W*/, 0x08/*E*/, 0x15/*R*/, 0x17/*T*/,
    KC_LSFT, 0x04/*A*/, 0x16/*S*/, 0x07/*D*/, 0x09/*F*/, 0x0A/*G*/,
    KC_LCTL, 0x1D/*Z*/, 0x1B/*X*/, 0x06/*C*/, 0x19/*V*/, 0x05/*B*/,
    KC_NO,   KC_NO,     KC_LGUI,   KC_LALT,   MO_1,      KC_SPC,

    // Right Half (Rows 0..4, Cols 0..5)
    0x23/*6*/, 0x24/*7*/, 0x25/*8*/, 0x26/*9*/, 0x27/*0*/, KC_BSPC,
    0x1C/*Y*/, 0x18/*U*/, 0x0C/*I*/, 0x12/*O*/, 0x13/*P*/, KC_BSLS,
    0x0B/*H*/, 0x0D/*J*/, 0x0E/*K*/, 0x0F/*L*/, KC_SCLN,   KC_QUOT,
    0x11/*N*/, 0x10/*M*/, KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,
    KC_ENT,    KC_DEL,    KC_RALT,   KC_RGUI,   KC_NO,     KC_NO
  },
  // LAYER 1: Symbols & Navigation
  {
    // Left Half
    KC_GRV,  0x3A/*F1*/, 0x3B/*F2*/, 0x3C/*F3*/, 0x3D/*F4*/, 0x3E/*F5*/,
    KC_TAB,  KC_NO,      KC_UP,      KC_NO,      KC_NO,      KC_NO,
    KC_LSFT, KC_LEFT,    KC_DOWN,    KC_RGHT,    KC_NO,      KC_NO,
    KC_LCTL, KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
    KC_NO,   KC_NO,      KC_LGUI,    KC_LALT,    MO_1,       KC_SPC,

    // Right Half
    0x3F/*F6*/, 0x40/*F7*/, 0x41/*F8*/, 0x42/*F9*/, 0x43/*F10*/, KC_DEL,
    KC_NO,      KC_MINS,    KC_EQL,     KC_LBRC,    KC_RBRC,     KC_NO,
    KC_LEFT,    KC_DOWN,    KC_UP,      KC_RGHT,    KC_NO,       KC_NO,
    KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,       KC_RSFT,
    KC_ENT,     KC_BSPC,    KC_RALT,    KC_RGUI,    KC_NO,       KC_NO
  }
};

// Standard HID Keyboard Report Map (6KRO Input + LED Output, Report ID 1)
const uint8_t REPORT_MAP[] = {
  0x05, 0x01,       // Usage Page (Generic Desktop Ctrls)
  0x09, 0x06,       // Usage (Keyboard)
  0xA1, 0x01,       // Collection (Application)
  0x85, 0x01,       //   Report ID (1)
  0x05, 0x07,       //   Usage Page (Kbrd/Keypad)
  0x19, 0xE0,       //   Usage Minimum (0xE0)
  0x29, 0xE7,       //   Usage Maximum (0xE7)
  0x15, 0x00,       //   Logical Minimum (0)
  0x25, 0x01,       //   Logical Maximum (1)
  0x75, 0x01,       //   Report Size (1)
  0x95, 0x08,       //   Report Count (8)
  0x81, 0x02,       //   Input (Data,Var,Abs) - Modifiers
  0x95, 0x01,       //   Report Count (1)
  0x75, 0x08,       //   Report Size (8)
  0x81, 0x01,       //   Input (Const,Array,Abs) - Reserved
  0x95, 0x05,       //   Report Count (5)
  0x75, 0x01,       //   Report Size (1)
  0x05, 0x08,       //   Usage Page (LEDs)
  0x19, 0x01,       //   Usage Minimum (Num Lock)
  0x29, 0x05,       //   Usage Maximum (Kana)
  0x91, 0x02,       //   Output (Data,Var,Abs) - LEDs
  0x95, 0x01,       //   Report Count (1)
  0x75, 0x03,       //   Report Size (3)
  0x91, 0x01,       //   Output (Const,Array,Abs) - LED Padding
  0x95, 0x06,       //   Report Count (6)
  0x75, 0x08,       //   Report Size (8)
  0x15, 0x00,       //   Logical Minimum (0)
  0x25, 0x65,       //   Logical Maximum (101)
  0x05, 0x07,       //   Usage Page (Kbrd/Keypad)
  0x19, 0x00,       //   Usage Minimum (0x00)
  0x29, 0x65,       //   Usage Maximum (0x65)
  0x81, 0x00,       //   Input (Data,Array,Abs) - 6 Keycodes
  0xC0              // End Collection
};

// THIS *hopefully* is the solution to fix windows and macOS
// Mandatory Device Information Service (0x180A) with PnP ID (0x2A50)
BLEService devInfoService("180A");
BLECharacteristic pnpIdChar("2A50", BLERead, 7);

// BLE HID Service & Characteristics (0x1812)
BLEService hidService("1812");
BLECharacteristic hidInfoChar("2A4A", BLERead, 4);
BLECharacteristic reportMapChar("2A4B", BLERead, sizeof(REPORT_MAP));
BLECharacteristic hidControlChar("2A4C", BLEWriteWithoutResponse, 1);
BLECharacteristic protocolModeChar("2A4E", BLERead | BLEWriteWithoutResponse, 1);
BLECharacteristic inputReportChar("2A4D", BLERead | BLENotify, 8);
BLECharacteristic outputReportChar("2A4D", BLERead | BLEWrite | BLEWriteWithoutResponse, 1);

uint8_t inputRefData[2]  = { 0x01, 0x01 }; // Report ID 1, Type Input (1)
uint8_t outputRefData[2] = { 0x01, 0x02 }; // Report ID 1, Type Output (2)
BLEDescriptor inputRefDesc("2908", inputRefData, 2);
BLEDescriptor outputRefDesc("2908", outputRefData, 2);

// battery so i dont forget later (0x180F)
// BLEService batteryService("180F");
// BLEUnsignedCharCharacteristic batteryLevelChar("2A19", BLERead | BLENotify);

// Central state for Secondary (Right) Half
BLEDevice rightPeripheral;
BLECharacteristic rightMatrixChar;
bool isScanning = false;
unsigned long scanCycleStart = 0;
const unsigned long SCAN_ACTIVE_MS = 1500; // Scan 1.5s, leave radio free 4.5s for host pairing
const unsigned long SCAN_PERIOD_MS = 6000;

// Matrix & Report state
const unsigned long DEBOUNCE_MS = 15;
uint32_t leftRaw = 0;
uint32_t leftDebounced = 0;
uint32_t rightDebounced = 0;
unsigned long lastDebounceTime[NUM_ROWS * NUM_COLS] = { 0 };
uint8_t lastHidReport[8] = { 0 };
bool hostWasConnected = false;
