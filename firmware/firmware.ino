/*
 * Sistem Presensi menggunakan NFC.
 * Author: Semuel Julio Tangkuman
 * 
 * Main firmware file 
 */

#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_PN532.h>

// Header Modul
#include "config.h"
#include "buzzer.h"
#include "nfc_reader.h"
#include "wifi_manager.h"
#include "backend_api.h"

// Objek Global
Adafruit_PN532 nfc(PN532_IRQ, PN532_RESET);

unsigned long lastPingTime = 0;
unsigned long lastWiFiCheck = 0;
unsigned long attendanceCount = 0;
unsigned long errorCount = 0;

void setup() {
  // Mulai Buzzer
  buzzerInit();
  delay(100);

  // Mulai interface I2C
  Wire.begin(PN532_SDA, PN532_SCL);

  // Mulai modul PN532
  if (!nfcInit(&nfc)) {
    // Serial.println(F("PN532 initialization failed!"));
    while (1) {
      beepError();
      delay(3000);
    }
  }

  // Connect to WiFi
  connectWiFi();

  // Send startup status
  if (isWiFiConnected()) {
    //  Serial.println("WiFi Connected!");
    AUTH_TOKEN = authenticateWithEmail();
    // Serial.printf(AUTH_TOKEN.c_str());
    if (!AUTH_TOKEN) {
      while (1) {
        beepError();
      }
    }
    sendDeviceStatus("Healthy", "Device started successfully");
  }

  beepSuccess();
  lastPingTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // Cek WiFi berkala
  if (currentMillis - lastWiFiCheck >= WIFI_CHECK_INTERVAL) {
    lastWiFiCheck = currentMillis;
    if (!isWiFiConnected()) {
      sendDeviceStatus("Failure", "WiFi disconnected, reconnecting...");
      connectWiFi();
    }
  }

  // Ping kesehatan berkala
  if (currentMillis - lastPingTime >= PING_INTERVAL_MS) {
    lastPingTime = currentMillis;
    sendHealthPing(attendanceCount, errorCount);
  }

  String token = "";

  // Baca HCE HP
  token = readHCECard(&nfc);

  // Proses token
  if (token.length() > 0) {
    if (sendAttendanceToBackend(token)) {
      attendanceCount++;
      beepSuccess();
    } else {
      errorCount++;
      beepError();
    }
    delay(2000);
  }

  delay(100);
}