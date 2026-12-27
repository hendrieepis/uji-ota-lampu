#include <Arduino.h>
// VERSI diisi otomatis oleh versi.py dari git describe
#include "ota.h"

void setup() {
  Serial.begin(115200);
  Serial.println("Lampu taman " VERSI);
  Serial.println("Batas cahaya sudah diperbaiki");
  WiFi.begin();  // memakai Wi-Fi yang tersimpan di alat
  while (WiFi.status() != WL_CONNECTED && millis() < 60000) delay(100);
  sahkanFirmware(WiFi.status() == WL_CONNECTED);
}

void loop() {
  static unsigned long terakhir = 0;
  if (terakhir == 0 || millis() - terakhir > JEDA_CEK) {
    terakhir = millis();
    if (WiFi.status() == WL_CONNECTED) cekUpdate();
  }
}
