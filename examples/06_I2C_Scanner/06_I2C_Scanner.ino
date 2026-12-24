// 06_I2C_Scanner — scans the I2C bus and reports any device addresses
// found. Wire a known I2C device to SDA (IO18, J2 pin 9) and
// SCL (IO38, J2 pin 11), plus 3V3 and GND from J3. See docs/testing.md.
//
// Pass: your device's known address is reported.

#include <Wire.h>
#include <IINOT_BoardGuard.h>

#define SDA_PIN 18  // IO18, J2 pin 9
#define SCL_PIN 38  // IO38, J2 pin 11

void setup() {
  Serial.begin(115200);
  delay(1000);
  IINOT_printBoardBanner();
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("\n=== I2C BUS SCAN ===");

  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Device found at 0x%02X\n", addr);
      found++;
    }
  }
  Serial.printf("Status: %s\n", found > 0 ? "PASS [X]" : "FAIL [ ]");
}

void loop() {}
