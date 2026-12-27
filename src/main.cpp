#include <Arduino.h>
// VERSI diisi otomatis oleh versi.py dari git describe
#include "ota.h"
#include "lampu.h"

const int SENSOR = 34;
const int LAMPU = 5;

void setup() {
  Serial.begin(115200);
  pinMode(LAMPU, OUTPUT);
  Serial.println("Lampu taman " VERSI);
  WiFi.begin();  // memakai Wi-Fi yang tersimpan di alat
  while (WiFi.status() != WL_CONNECTED && millis() < 60000) delay(100);
  sahkanFirmware(WiFi.status() == WL_CONNECTED);
}

void loop() {
  static unsigned long terakhir = 0;
  if (terakhir == 0 || millis() - terakhir > 3600000UL) {
    terakhir = millis();
    if (WiFi.status() == WL_CONNECTED) cekUpdate();
  }

  static bool menyala = false;
  menyala = harusMenyala(analogRead(SENSOR), menyala);
  digitalWrite(LAMPU, menyala);
  delay(1000);
}
