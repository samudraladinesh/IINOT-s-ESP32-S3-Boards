// 01_Blink — confirms your toolchain is set up correctly.
// No wiring needed. See docs/getting-started.md for board profile settings.
//
// Pass: the onboard user LED (D5, on IO2) blinks at 500 ms.

#define LED_PIN 2 // IO2 - onboard D5 user LED

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
}
