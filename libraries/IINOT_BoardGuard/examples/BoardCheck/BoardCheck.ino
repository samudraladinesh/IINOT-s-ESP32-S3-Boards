/*
 * BoardCheck.ino
 *
 * Minimal sketch demonstrating IINOT_BoardGuard. Flash this first on
 * a new board to confirm Tools > Board is set correctly before doing
 * anything else - if the wrong profile is selected, this won't even
 * compile (see the #error message it gives you instead).
 */

#include <IINOT_BoardGuard.h>

void setup() {
  delay(1500);  // rail stabilization delay, same as the other examples
  Serial.begin(115200);
  delay(300);

  IINOT_printBoardBanner();

  Serial.println("If you can read this, the board profile is correct.");
}

void loop() {
}
