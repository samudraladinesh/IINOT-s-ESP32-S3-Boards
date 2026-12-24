// 08_UART0_Echo — echoes bytes received on the hardware UART0 pins back
// out the same port. This is separate from the native-USB Serial console.
// Wire an external USB-UART adapter: adapter TX -> IO44 (J2 pin 12),
// adapter RX -> IO43 (J2 pin 13), adapter GND -> any board GND.
// See docs/testing.md section 7.
//
// Pass: characters typed into the external adapter's terminal echo back.
//
// Note: this sketch deliberately never calls Serial.begin() (it only
// uses Serial0/UART0) - the include below still gives you the
// compile-time board-profile check, it just doesn't print a banner.
#include <IINOT_BoardGuard.h>

void setup() {
  Serial0.begin(115200, SERIAL_8N1, 44, 43); // RX=IO44, TX=IO43
}

void loop() {
  if (Serial0.available()) {
    Serial0.write(Serial0.read());
  }
}
