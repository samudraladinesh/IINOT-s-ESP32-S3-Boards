// 07_ADC_Read — reads an analog voltage on IO12 (J2 pin 2 / D0) and
// prints it once per second. See docs/testing.md section 7.
//
// Pass: reported voltage tracks an applied reference within ~5%.
// Run with Wi-Fi off - IO12 is on ADC2, which shares hardware with the
// Wi-Fi driver and can read unreliably while the radio is active.

#include <IINOT_BoardGuard.h>

#define ADC_PIN 12  // IO12 / ADC2 channel, J2 pin 2 (D0)

void setup() {
  Serial.begin(115200);
  delay(1000);
  IINOT_printBoardBanner();
  Serial.println("\n=== ADC FUNCTIONAL TEST ===");
}

void loop() {
  int raw = analogRead(ADC_PIN);
  float volts = raw * (3.3 / 4095.0);
  Serial.printf("Raw: %4d   Voltage: %.2f V\n", raw, volts);
  delay(500);
}
