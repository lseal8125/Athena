const uint8_t NUM_ROWS = 5;
const uint8_t NUM_COLS = 6;
const uint8_t ROWS[NUM_ROWS] = { 8, 9, 10, 11, 12 };
const uint8_t COLUMNS[NUM_COLS] = { 7, 6, 5, 4, 3, 2 };

// comm with other board. match.
const char* SPLIT_SERVICE_UUID = "19b10000-e8f2-537e-4f6c-d104768a1214";
const char* SPLIT_CHAR_UUID    = "19b10001-e8f2-537e-4f6c-d104768a1214";

BLEService splitService(SPLIT_SERVICE_UUID);
BLECharacteristic matrixChar(SPLIT_CHAR_UUID, BLERead | BLENotify, sizeof(uint32_t));

// debounce state
const unsigned long DEBOUNCE_MS = 15;
uint32_t rawMatrix = 0;
uint32_t debouncedMatrix = 0;
uint32_t lastSentMatrix = 0xFFFFFFFF;
unsigned long lastDebounceTime[NUM_ROWS * NUM_COLS] = { 0 };