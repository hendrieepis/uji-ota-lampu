// Tahap 3: LED berkedip, Wi-Fi, dan update dari GitHub.
#include <Arduino.h>
#include "ota.h"

#define LED 2      // sesuaikan dengan pin LED di board kalian
#define JEDA 200   // milidetik

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  // WiFi.begin();  // sengaja kosong: memakai Wi-Fi yang tersimpan
  while (WiFi.status() != WL_CONNECTED && millis() < 60000) delay(100);
  sahkanFirmware(WiFi.status() == WL_CONNECTED);
}

void loop() {
  // Mengecek GitHub sekali setelah menyala, lalu tiap satu jam.
  static unsigned long terakhir = 0;
  if (terakhir == 0 || millis() - terakhir > 3600000UL) {
    terakhir = millis();
    if (WiFi.status() == WL_CONNECTED) cekUpdate();
  }

  digitalWrite(LED, HIGH);
  delay(JEDA);
  digitalWrite(LED, LOW);
  delay(JEDA);
  Serial.printf("%s: kedip, jeda %d ms\n", VERSI, JEDA);
}
