// 04_Deep_Sleep — sleeps for 20 s at a time, printing a boot counter and
// wake cause before each cycle. See docs/testing.md section 6 and
// docs/power.md for what deep sleep does and doesn't affect on this board.
//
// Pass: bootCount increments by 1 each cycle; wakeReason reads TIMER from
// the second cycle onward (the first boot after flashing is expected to
// show a non-timer cause).

#include <Arduino.h>
#include "esp_sleep.h"
#include <IINOT_BoardGuard.h>

#define WAKE_INTERVAL_SECONDS 20
RTC_DATA_ATTR int bootCount = 0;

void setup() {
  delay(1500); // rail stabilization delay
  Serial.begin(115200);
  delay(300);

  IINOT_printBoardBanner();

  bootCount++;
  esp_sleep_wakeup_cause_t wakeReason = esp_sleep_get_wakeup_cause();

  Serial.println("\n=== ESP32-S3 DEEP SLEEP TEST ===");
  Serial.printf("Boot count: %d\n", bootCount);
  Serial.printf("Wakeup cause: %d (%s)\n", wakeReason,
    wakeReason == ESP_SLEEP_WAKEUP_TIMER ? "TIMER" : "OTHER/POWER-ON");
  Serial.printf("Entering Deep Sleep for %d seconds...\n", WAKE_INTERVAL_SECONDS);
  Serial.flush();

  // Detach native USB CDC before sleeping - expect your USB-C port to
  // visibly disconnect here and re-enumerate on wake.
  Serial.end();
  delay(100);

  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
  esp_sleep_enable_timer_wakeup((uint64_t)WAKE_INTERVAL_SECONDS * 1000000ULL);
  esp_sleep_config_gpio_isolate();
  esp_deep_sleep_start();
}

void loop() {
  // Never reached - deep sleep wake restarts execution from setup().
}
