#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

const int START_BUTTON_PIN = 3;

bool started = false;

void drawTitleScreen() {
  tft.fillScreen(TFT_BLACK);

  tft.drawRect(5, 5, tft.width() - 10, tft.height() - 10, TFT_CYAN);

  tft.setTextDatum(MC_DATUM);

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(3);
  tft.drawString("POCKET ARCADE", tft.width() / 2, 80);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("PRESS START", tft.width() / 2, 150);
}

void drawStartedScreen() {
  tft.fillScreen(TFT_BLACK);

  tft.drawRect(5, 5, tft.width() - 10, tft.height() - 10, TFT_GREEN);

  tft.setTextDatum(MC_DATUM);

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(3);
  tft.drawString("START!", tft.width() / 2, tft.height() / 2);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(START_BUTTON_PIN, INPUT_PULLUP);

  // Turn on display backlight
  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH);

  tft.init();
  tft.setRotation(1);

  drawTitleScreen();

  Serial.println("Pocket Arcade ready!");
}

void loop() {
  if (!started && digitalRead(START_BUTTON_PIN) == LOW) {
    started = true;

    Serial.println("Start button pressed!");

    drawStartedScreen();

    while (digitalRead(START_BUTTON_PIN) == LOW) {
      delay(10);
    }

    delay(50);
  }
}