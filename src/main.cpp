#include <Arduino.h>
#include <TFT_eSPI.h>

#include "input.h"

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite screenBuffer = TFT_eSprite(&tft);

// Increase this if the tilt switches are still too sensitive.
// Decrease it if they feel too slow.
const unsigned long TILT_CONFIRM_TIME = 400;

struct TiltFilter {
  bool candidateState = false;
  bool stableState = false;
  unsigned long candidateStart = 0;
};

TiltFilter tiltLeftFilter;
TiltFilter tiltRightFilter;

void updateTiltFilter(TiltFilter& filter, bool rawState) {
  unsigned long now = millis();

  // The raw input changed, so restart the timer.
  if (rawState != filter.candidateState) {
    filter.candidateState = rawState;
    filter.candidateStart = now;
  }

  // Only accept the new value after it stays stable.
  if (filter.candidateState != filter.stableState &&
      now - filter.candidateStart >= TILT_CONFIRM_TIME) {
    filter.stableState = filter.candidateState;
  }
}

void drawControl(const char* label, int x, int y, int width, int height,
                 bool active) {
  uint16_t background = active ? TFT_GREEN : TFT_DARKGREY;

  uint16_t textColour = active ? TFT_BLACK : TFT_WHITE;

  screenBuffer.fillRoundRect(x, y, width, height, 5, background);

  screenBuffer.drawRoundRect(x, y, width, height, 5, TFT_WHITE);

  screenBuffer.setTextDatum(MC_DATUM);
  screenBuffer.setTextColor(textColour, background);
  screenBuffer.setTextSize(1);

  screenBuffer.drawString(label, x + width / 2, y + height / 2);
}

void drawInputScreen() {
  screenBuffer.fillSprite(TFT_BLACK);

  screenBuffer.setTextDatum(TC_DATUM);
  screenBuffer.setTextColor(TFT_CYAN, TFT_BLACK);
  screenBuffer.setTextSize(2);

  screenBuffer.drawString("POCKET ARCADE INPUT TEST", screenBuffer.width() / 2,
                          8);

  // D-pad: normal, unfiltered inputs
  drawControl("UP", 55, 45, 50, 35, isPressed(UP_MASK));

  drawControl("LEFT", 10, 85, 50, 35, isPressed(LEFT_MASK));

  drawControl("RIGHT", 100, 85, 50, 35, isPressed(RIGHT_MASK));

  drawControl("DOWN", 55, 125, 50, 35, isPressed(DOWN_MASK));

  // Start and stop: normal, unfiltered inputs
  drawControl("START", 180, 50, 65, 35, isPressed(START_MASK));

  drawControl("STOP", 180, 95, 65, 35, isPressed(STOP_MASK));

  // Tilt switches: filtered inputs
  drawControl("TILT L", 145, 155, 75, 35, tiltLeftFilter.stableState);

  drawControl("TILT R", 230, 155, 75, 35, tiltRightFilter.stableState);

  screenBuffer.setTextDatum(TC_DATUM);
  screenBuffer.setTextColor(TFT_YELLOW, TFT_BLACK);
  screenBuffer.setTextSize(1);

  String filterText = "Tilt filter: " + String(TILT_CONFIRM_TIME) + " ms";

  screenBuffer.drawString(filterText, screenBuffer.width() / 2, 210);

  screenBuffer.pushSprite(0, 0);
}

uint8_t getDisplayedState() {
  uint8_t state = getCurrentInputs();

  // Remove the raw tilt bits.
  state &= ~TILT_LEFT_MASK;
  state &= ~TILT_RIGHT_MASK;

  // Add the filtered tilt bits.
  if (tiltLeftFilter.stableState) {
    state |= TILT_LEFT_MASK;
  }

  if (tiltRightFilter.stableState) {
    state |= TILT_RIGHT_MASK;
  }

  return state;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  screenBuffer.setColorDepth(16);

  if (screenBuffer.createSprite(tft.width(), tft.height()) == nullptr) {
    Serial.println("Failed to create screen buffer");

    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setTextSize(2);

    tft.drawString("BUFFER ERROR", tft.width() / 2, tft.height() / 2);

    while (true) {
      delay(1000);
    }
  }

  initializeShiftRegister();
  updateInput();

  bool rawTiltLeft = isPressed(TILT_LEFT_MASK);

  bool rawTiltRight = isPressed(TILT_RIGHT_MASK);

  // Start the filters from the current physical positions.
  tiltLeftFilter.candidateState = rawTiltLeft;
  tiltLeftFilter.stableState = rawTiltLeft;
  tiltLeftFilter.candidateStart = millis();

  tiltRightFilter.candidateState = rawTiltRight;
  tiltRightFilter.stableState = rawTiltRight;
  tiltRightFilter.candidateStart = millis();

  drawInputScreen();

  Serial.println("Filtered input display ready");
}

void loop() {
  static uint8_t previousDisplayState = 255;

  updateInput();

  bool rawTiltLeft = isPressed(TILT_LEFT_MASK);

  bool rawTiltRight = isPressed(TILT_RIGHT_MASK);

  updateTiltFilter(tiltLeftFilter, rawTiltLeft);

  updateTiltFilter(tiltRightFilter, rawTiltRight);

  uint8_t displayState = getDisplayedState();

  // Only redraw when a normal button or filtered tilt changes.
  if (displayState != previousDisplayState) {
    drawInputScreen();
    previousDisplayState = displayState;
  }

  delay(5);
}