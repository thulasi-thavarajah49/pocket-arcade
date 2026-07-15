#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting display test...");

  // Explicitly turn on the backlight
  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH);

  Serial.println("Backlight enabled");

  tft.init();

  Serial.println("TFT initialized successfully!");

  tft.setRotation(1);

  Serial.println("Showing RED");
  tft.fillScreen(TFT_RED);
  delay(2000);

  Serial.println("Showing GREEN");
  tft.fillScreen(TFT_GREEN);
  delay(2000);

  Serial.println("Showing BLUE");
  tft.fillScreen(TFT_BLUE);
  delay(2000);

  Serial.println("Showing title screen");

  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setTextDatum(MC_DATUM);

  tft.drawString("POCKET ARCADE", tft.width() / 2, tft.height() / 2);

  Serial.println("Display test complete");
}

void loop() {}