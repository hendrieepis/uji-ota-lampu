#pragma once

// Isinya cuma keputusan: tidak ada pin, tidak ada Arduino.h.
// Karena itu bisa diuji di laptop.

// Makin terang, angkanya makin besar (0 sampai 4095).
const int BATAS_NYALA = 3500;  // di bawah ini, lampu dinyalakan
const int BATAS_MATI = 3700;   // di atas ini, lampu dimatikan

inline bool harusMenyala(int cahaya, bool menyala) {
  if (menyala) return cahaya < BATAS_MATI;
  return cahaya < BATAS_NYALA;
}
