#include <Arduino.h>
#include <TFT_eSPI.h>

#include "input.h"

TFT_eSPI tft = TFT_eSPI();

void drawControl(const char* label, int x, int y, int width, int height,
                 bool active) {
  uint16_t background = active ? TFT_GREEN : TFT_DARKGREY;
  uint16_t textColour = active ? TFT_BLACK : TFT_WHITE;

  tft.fillRoundRect(x, y, width, height, 5, background);
  tft.drawRoundRect(x, y, width, height, 5, TFT_WHITE);

  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(textColour, background);
  tft.setTextSize(1);
  tft.drawString(label, x + width / 2, y + height / 2);
}

void drawInputScreen() {
  tft.fillScreen(TFT_BLACK);

  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("INPUT TEST", tft.width() / 2, 8);

  // D-pad
  drawControl("UP", 50, 45, 50, 35, isPressed(UP_MASK));
  drawControl("LEFT", 5, 85, 50, 35, isPressed(LEFT_MASK));
  drawControl("RIGHT", 95, 85, 50, 35, isPressed(RIGHT_MASK));
  drawControl("DOWN", 50, 125, 50, 35, isPressed(DOWN_MASK));

  // Start and stop
  drawControl("START", 170, 50, 65, 35, isPressed(START_MASK));
  drawControl("STOP", 170, 95, 65, 35, isPressed(STOP_MASK));

  // Tilt switches
  drawControl("TILT L", 150, 150, 75, 35, isPressed(TILT_LEFT_MASK));

  drawControl("TILT R", 235, 150, 75, 35, isPressed(TILT_RIGHT_MASK));
}

void setup() {
  Serial.begin(115200);

  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH);

  tft.init();
  tft.setRotation(1);

  initializeShiftRegister();
  updateInput();

  drawInputScreen();
}

void loop() {
  static uint8_t previousDisplayState = 255;

  updateInput();

  uint8_t currentState = getCurrentInputs();

  // Only redraw when an input changes
  if (currentState != previousDisplayState) {
    drawInputScreen();
    previousDisplayState = currentState;
  }

  delay(20);
}