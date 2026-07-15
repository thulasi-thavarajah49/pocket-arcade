#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  Serial.begin(115200);

  delay(1000);  // Wait for Serial to initialize

  Serial.println();
  Serial.println("====================");
  Serial.println("Pocket Arcade");
  Serial.println("Board bring-up passed!");
  Serial.println("====================");
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("Hello, World!");
  delay(1000);
}

// put function definitions here:
int myFunction(int x, int y) { return x + y; }