// 05_GPIO_Loopback — jumper two header pins together, set OUT_PIN/IN_PIN
// to match, and flash. See docs/testing.md section 7.
//
// Pass: 0 mismatches reported over 20 toggle cycles.
// Defaults below test J2 pin 2 (D0/IO12) jumpered to J2 pin 3 (D1/IO13) -
// change these to test other pin pairs, and please report which pairs
// you've tested in your Test Report issue.

#include <IINOT_BoardGuard.h>

#define OUT_PIN 12  // J2 pin 2 (D0) -> IO12
#define IN_PIN  13  // J2 pin 3 (D1) -> IO13, jumpered to OUT_PIN
#define CYCLES  20

void setup() {
  Serial.begin(115200);
  delay(1000);
  IINOT_printBoardBanner();
  pinMode(OUT_PIN, OUTPUT);
  pinMode(IN_PIN, INPUT);

  Serial.println("\n=== GPIO LOOPBACK TEST ===");
  int mismatches = 0;
  for (int i = 0; i < CYCLES; i++) {
    digitalWrite(OUT_PIN, HIGH);
    delay(5);
    if (digitalRead(IN_PIN) != HIGH) mismatches++;

    digitalWrite(OUT_PIN, LOW);
    delay(5);
    if (digitalRead(IN_PIN) != LOW) mismatches++;
  }
  Serial.printf("Mismatches: %d / %d\n", mismatches, CYCLES * 2);
  Serial.printf("Status: %s\n", mismatches == 0 ? "PASS [X]" : "FAIL [ ]");
}

void loop() {}
