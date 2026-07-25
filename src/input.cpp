#include "input.h"

#include <Arduino.h>

const int LOAD_PIN = 43;
const int CLOCK_PIN = 16;
const int DATA_PIN = 44;

const uint8_t RIGHT_MASK = 0b00000001;
const uint8_t TILT_RIGHT_MASK = 0b00000010;
const uint8_t UP_MASK = 0b00000100;
const uint8_t START_MASK = 0b00001000;
const uint8_t STOP_MASK = 0b00010000;
const uint8_t TILT_LEFT_MASK = 0b00100000;
const uint8_t DOWN_MASK = 0b01000000;
const uint8_t LEFT_MASK = 0b10000000;

static uint8_t currentInputs = 0;
static uint8_t previousInputs = 0;

void initializeShiftRegister() {
  pinMode(LOAD_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, INPUT);

  digitalWrite(LOAD_PIN, HIGH);
  digitalWrite(CLOCK_PIN, LOW);

  currentInputs = readShiftRegister();
  previousInputs = currentInputs;
}

uint8_t readShiftRegister() {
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

void updateInput() {
  previousInputs = currentInputs;
  currentInputs = readShiftRegister();
}

bool isPressed(uint8_t mask) { return (currentInputs & mask) != 0; }

bool wasJustPressed(uint8_t mask) {
  bool wasReleasedBefore = (previousInputs & mask) == 0;
  bool isPressedNow = (currentInputs & mask) != 0;

  return wasReleasedBefore && isPressedNow;
}

bool wasJustReleased(uint8_t mask) {
  bool wasPressedBefore = (previousInputs & mask) != 0;
  bool isReleasedNow = (currentInputs & mask) == 0;

  return wasPressedBefore && isReleasedNow;
}

uint8_t getCurrentInputs() { return currentInputs; }

uint8_t getPressedButtons() { return (~previousInputs) & currentInputs; }