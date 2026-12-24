/*
 * IINOT_BoardGuard.h
 *
 * Catches the single most common support issue hobbyists hit with
 * this board: flashing succeeds, but Serial prints nothing, because
 * a generic "ESP32S3 Dev Module" (or "ESP32 Family Device") profile
 * was selected in Tools > Board instead of the board definition
 * shipped in boards/iinot_esp32s3/ of this repo (see
 * boards/iinot_esp32s3/INSTALL.md).
 *
 * #include this FIRST in a sketch (before setup()/loop()). If the
 * wrong board is selected, the build fails immediately with an
 * actionable message, instead of flashing "successfully" and then
 * silently producing no serial output.
 *
 * This only works if the IINOT board definition is installed -
 * that's what defines the ARDUINO_IINOT_ESP32S3_DEVBOARD macro this
 * file checks for (every Arduino board definition auto-defines
 * -DARDUINO_{build.board}; ours sets build.board=IINOT_ESP32S3_DEVBOARD).
 */

#ifndef IINOT_BOARD_GUARD_H
#define IINOT_BOARD_GUARD_H

#include <Arduino.h>

#ifndef ARDUINO_IINOT_ESP32S3_DEVBOARD
#error "Wrong board selected. Go to Tools > Board and pick 'IINOT ESP32-S3 Devboard (N8R8)' (search \"IINOT\" in the board selector). If it isn't listed yet, install the board definition in boards/iinot_esp32s3/ first - see boards/iinot_esp32s3/INSTALL.md. Selecting a generic 'ESP32S3 Dev Module' or 'ESP32 Family Device' instead is exactly what causes 'it flashes fine but Serial prints nothing'."
#endif

#if defined(ARDUINO_USB_CDC_ON_BOOT) && (ARDUINO_USB_CDC_ON_BOOT == 0)
#warning "USB CDC On Boot is set to Disabled for this build. Serial output over the USB-C port will not work until you set Tools > USB CDC On Boot > Enabled (the IINOT board definition sets this to Enabled by default - if you're seeing this, something changed it)."
#endif

// Prints a short identification banner once Serial is up, so you can
// visually confirm you're talking to the board you think you are -
// board identity, and the flash/PSRAM sizes actually reported by the
// chip at runtime (catches a flash-size/partition-scheme mismatch
// too, not just the board-profile mistake above).
inline void IINOT_printBoardBanner() {
  Serial.println();
  Serial.println(F("=== IINOT ESP32-S3 Devboard (N8R8) ==="));
  Serial.print(F("Board:  "));
  Serial.println(ARDUINO_BOARD);
  Serial.print(F("Flash:  "));
  Serial.print(ESP.getFlashChipSize() / (1024 * 1024));
  Serial.println(F(" MB"));
#ifdef BOARD_HAS_PSRAM
  Serial.print(F("PSRAM:  "));
  Serial.print(ESP.getPsramSize() / (1024 * 1024));
  Serial.println(F(" MB"));
#else
  Serial.println(F("PSRAM:  not compiled in (unexpected for this board - check your board selection)"));
#endif
  Serial.println(F("======================================="));
}

#endif /* IINOT_BOARD_GUARD_H */
