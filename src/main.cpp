#include <Arduino.h>

const int LOAD_PIN = 43;  // TXD
const int CLOCK_PIN = 16;
const int DATA_PIN = 44;  // RXD

uint8_t readShiftRegister() {
  // Capture all 8 input states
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

void printByte(uint8_t value) {
  for (int bit = 7; bit >= 0; bit--) {
    Serial.print((value >> bit) & 1);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LOAD_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, INPUT);

  digitalWrite(LOAD_PIN, HIGH);
  digitalWrite(CLOCK_PIN, LOW);

  Serial.println("74HC165 test ready");
}

void loop() {
  uint8_t buttons = readShiftRegister();

  Serial.print("Inputs: ");
  printByte(buttons);
  Serial.println();

  delay(200);
}