#include <unity.h>
#include "lampu.h"

void setUp() {}
void tearDown() {}

void malam_menyala() {
  TEST_ASSERT_TRUE(harusMenyala(300, false));
}

void siang_mati() {
  TEST_ASSERT_FALSE(harusMenyala(2800, true));
}

// Senja: angka sensor naik turun di sekitar 1500. Lampu tidak boleh berkedip.
void senja_tidak_berkedip() {
  TEST_ASSERT_TRUE(harusMenyala(1520, true));    // sedang menyala, tetap menyala
  TEST_ASSERT_FALSE(harusMenyala(1480, false));  // sedang mati, tetap mati
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(malam_menyala);
  RUN_TEST(siang_mati);
  RUN_TEST(senja_tidak_berkedip);
  UNITY_END();
}
