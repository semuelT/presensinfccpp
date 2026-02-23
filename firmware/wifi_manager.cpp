/*
 * WiFi Manager module implementation
 * Author: Semuel Julio Tangkuman
 */

#include "wifi_manager.h"
#include "config.h"

void connectWiFi() {
  // Serial.print(F("Connecting to WiFi..."));

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    // Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    // Serial.println(F(" Connected"));
    // Serial.print(F("IP Address: "));
    // Serial.println(WiFi.localIP());
  } else {
    // Serial.println(F(" Failed"));
  }
}

bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}
