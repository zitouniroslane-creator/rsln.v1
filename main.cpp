#include <Arduino.h>
#include <TFT_eSPI.h>
#include "modules.h"

constexpr int PIN_PWR_EN   = 46;
constexpr int PIN_ENC_A    = 2;
constexpr int PIN_ENC_B    = 1;
constexpr int PIN_ENC_BTN  = 0;

TFT_eSPI tft = TFT_eSPI();
int selectedIndex = 0;
int lastEncA = HIGH;

void drawMenu(const String& footer = "Tourne / appuie") {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 8);
  tft.println("rsln.V1");

  tft.setTextSize(1);
  for (int i = 0; i < getModuleCount(); ++i) {
    const ModuleInfo& m = getModule(i);
    int y = 38 + i * 20;
    if (i == selectedIndex) {
      tft.fillRect(6, y - 2, 158, 16, TFT_DARKGREEN);
      tft.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    } else {
      tft.setTextColor(TFT_SILVER, TFT_BLACK);
    }
    tft.setCursor(10, y + 2);
    tft.printf("> %s", m.name);
  }

  tft.fillRect(6, 285, 158, 24, TFT_NAVY);
  tft.setTextColor(TFT_CYAN, TFT_NAVY);
  tft.setCursor(10, 293);
  tft.print(footer);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PWR_EN, OUTPUT);
  digitalWrite(PIN_PWR_EN, HIGH);

  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_ENC_BTN, INPUT_PULLUP);
  lastEncA = digitalRead(PIN_ENC_A);

  tft.init();
  tft.setRotation(1);
  initModules();
  drawMenu();
}

void loop() {
  int encA = digitalRead(PIN_ENC_A);
  if (encA != lastEncA && encA == LOW) {
    int delta = (digitalRead(PIN_ENC_B) == HIGH) ? 1 : -1;
    int count = getModuleCount();
    selectedIndex = (selectedIndex + delta + count) % count;
    drawMenu();
    delay(120);
  }
  lastEncA = encA;

  if (digitalRead(PIN_ENC_BTN) == LOW) {
    delay(40);
    if (digitalRead(PIN_ENC_BTN) == LOW) {
      drawMenu("Scan...");
      String result = runModuleAction(selectedIndex);
      drawMenu(result);
      while (digitalRead(PIN_ENC_BTN) == LOW) {
        delay(10);
      }
    }
  }
}
