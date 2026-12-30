#include "modules.h"
#include <WiFi.h>

// Pins SD de pin_config.h (a brancher quand tu ajoutes SD.begin)
constexpr int PIN_SD_CS   = 39;
constexpr int PIN_SD_SCK  = 40;
constexpr int PIN_SD_MOSI = 41;
constexpr int PIN_SD_MISO = 38;

static ModuleInfo modules[static_cast<int>(ModuleId::Count)] = {
  {ModuleId::WifiScan, "Wi-Fi Scan", "Scan ESP32-S3 actif"},
  {ModuleId::BleScan,  "BLE Scan",   "Stub - ajouter NimBLE-Arduino"},
  {ModuleId::SubGhzExt,"Sub-GHz",    "Stub - CC1101 externe requis"},
  {ModuleId::IrExt,    "IR Tools",   "Stub - IR TX/RX requis"},
  {ModuleId::NfcExt,   "NFC Tools",  "Stub - PN532 requis"},
  {ModuleId::SdScripts,"SD Scripts", "Stub - /rsln/*.txt sur SD"}
};

void initModules() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

const ModuleInfo& getModule(int index) {
  if (index < 0) index = 0;
  if (index >= static_cast<int>(ModuleId::Count)) {
    index = static_cast<int>(ModuleId::Count) - 1;
  }
  return modules[index];
}

int getModuleCount() {
  return static_cast<int>(ModuleId::Count);
}

String runModuleAction(int index) {
  const ModuleInfo& m = getModule(index);
  if (m.id == ModuleId::WifiScan) {
    int n = WiFi.scanNetworks();
    String summary = "APs: " + String(n);
    Serial.printf("[rsln.V1] %s\n", summary.c_str());
    for (int i = 0; i < n && i < 5; ++i) {
      Serial.printf("  %d: %s (%d dBm)\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
    }
    return summary;
  }
  Serial.printf("[rsln.V1] %s: %s\n", m.name, m.status);
  return String(m.status);
}
