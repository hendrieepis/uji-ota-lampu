#pragma once
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_ota_ops.h>
#include "akar.h"

#define RILIS "https://github.com/hendrieepis/uji-ota-lampu/releases/latest/download/"

// Jangan langsung sahkan firmware baru; kita sahkan sendiri di sahkanFirmware().
extern "C" bool verifyRollbackLater() { return true; }

// Firmware baru yang tidak bisa tersambung ke Wi-Fi dibatalkan, kembali ke versi lama.
void sahkanFirmware(bool sehat) {
  esp_ota_img_states_t status;
  if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &status) != ESP_OK) return;
  if (status != ESP_OTA_IMG_PENDING_VERIFY) return;
  if (sehat) esp_ota_mark_app_valid_cancel_rollback();
  else esp_ota_mark_app_invalid_rollback_and_reboot();
}

// "v1.10" lebih baru dari "v1.9". Tulisan yang bukan versi dianggap tidak lebih baru.
bool lebihBaru(const char *a, const char *b) {
  int a1, a2, b1 = 0, b2 = 0;
  if (sscanf(a, "v%d.%d", &a1, &a2) != 2) return false;
  sscanf(b, "v%d.%d", &b1, &b2);
  return a1 != b1 ? a1 > b1 : a2 > b2;
}

String versiTerbaru() {
  WiFiClientSecure koneksi;
  koneksi.setCACert(AKAR);
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(koneksi, RILIS "versi.txt");
  String versi = http.GET() == 200 ? http.getString() : "";
  http.end();
  versi.trim();
  return versi;
}

void cekUpdate() {
  Preferences catatan;
  catatan.begin("ota");
  String baru = versiTerbaru();
  Serial.println("Terbaru di GitHub: " + (baru == "" ? String("tidak terjangkau") : baru));
  if (!lebihBaru(baru.c_str(), VERSI)) return;
  if (catatan.isKey("dicoba") && baru == catatan.getString("dicoba")) return;  // pernah dicoba, lalu mundur

  Serial.println("Versi baru: " + baru);
  WiFiClientSecure koneksi;
  koneksi.setCACert(AKAR);
  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpUpdate.rebootOnUpdate(false);
  if (httpUpdate.update(koneksi, RILIS "firmware.bin") == HTTP_UPDATE_OK) {
    catatan.putString("dicoba", baru);
    ESP.restart();
  }
  Serial.println("Gagal: " + httpUpdate.getLastErrorString());
}
