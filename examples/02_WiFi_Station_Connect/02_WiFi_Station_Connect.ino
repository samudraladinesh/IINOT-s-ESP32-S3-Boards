// 02_WiFi_Station_Connect — joins your Wi-Fi network and reports IP + RSSI.
// Edit ssid/password below before flashing. See docs/testing.md section 3.
//
// Pass: prints an IP address and RSSI within 10 seconds; another device
// on the same network can ping that IP.

#include <WiFi.h>
#include <IINOT_BoardGuard.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

void setup() {
  Serial.begin(115200);
  delay(1000);
  IINOT_printBoardBanner();
  Serial.println("\n=== WI-FI STATION CONNECT TEST ===");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(250);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nConnected. IP: %s  RSSI: %d dBm\n",
                  WiFi.localIP().toString().c_str(), WiFi.RSSI());
    Serial.println("Status: PASS [X]");
  } else {
    Serial.println("\nFailed to connect within 10s.");
    Serial.println("Status: FAIL [ ]");
  }
}

void loop() {}
