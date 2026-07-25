#include <Arduino.h>

const int LOAD_PIN = 43;   // TXD -> 74HC165 pin 1
const int CLOCK_PIN = 16;  // IO16 -> 74HC165 pin 2
const int DATA_PIN = 44;   // RXD <- 74HC165 pin 9

// Your exact input mapping
const uint8_t RIGHT_MASK = 0b00000001;  // pin 11
const uint8_t TILT2_MASK = 0b00000010;  // pin 12
const uint8_t UP_MASK = 0b00000100;     // pin 13
const uint8_t START_MASK = 0b00001000;  // pin 14
const uint8_t STOP_MASK = 0b00010000;   // pin 3
const uint8_t TILT1_MASK = 0b00100000;  // pin 4
const uint8_t DOWN_MASK = 0b01000000;   // pin 5
const uint8_t LEFT_MASK = 0b10000000;   // pin 6

uint8_t readShiftRegister() {
  // Capture all eight input states
  digitalWrite(LOAD_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(LOAD_PIN, HIGH);
  delayMicroseconds(5);

  uint8_t value = 0;

  for (int i = 0; i < 8; i++) {
    value <<= 1;

    if (digitalRead(DATA_PIN) == HIGH) {
      value |= 1;
    }

    digitalWrite(CLOCK_PIN, HIGH);
    delayMicroseconds(5);
    digitalWrite(CLOCK_PIN, LOW);
    delayMicroseconds(5);
  }

  return value;
}

void printBinary(uint8_t value) {
  for (int bit = 7; bit >= 0; bit--) {
    Serial.print((value >> bit) & 1);
  }
}

void printActiveControls(uint8_t inputs) {
  if (inputs == 0) {
    Serial.print("NONE");
    return;
  }

  if (inputs & UP_MASK) Serial.print("UP ");
  if (inputs & DOWN_MASK) Serial.print("DOWN ");
  if (inputs & LEFT_MASK) Serial.print("LEFT ");
  if (inputs & RIGHT_MASK) Serial.print("RIGHT ");
  if (inputs & START_MASK) Serial.print("START ");
  if (inputs & STOP_MASK) Serial.print("STOP ");
  if (inputs & TILT1_MASK) Serial.print("TILT1 ");
  if (inputs & TILT2_MASK) Serial.print("TILT2 ");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LOAD_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, INPUT);

  digitalWrite(LOAD_PIN, HIGH);
  digitalWrite(CLOCK_PIN, LOW);

  Serial.println("Pocket Arcade input test");
}

void loop() {
  static uint8_t previousInputs = 255;

  uint8_t inputs = readShiftRegister();

  // Only print when something changes
  if (inputs != previousInputs) {
    Serial.print("Inputs: ");
    printBinary(inputs);

    Serial.print(" | Active: ");
    printActiveControls(inputs);

    Serial.println();
    previousInputs = inputs;
  }

  delay(20);
}