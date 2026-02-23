/*
 * Backend API module implementation
 * Author: Semuel Julio Tangkuman
 */

#include "backend_api.h"
#include "config.h"
#include "buzzer.h"
#include <WiFi.h>
#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

static WiFiClient wifiClient;

String authenticateWithEmail() {
  HTTPClient http;
  String url = String(API_BASE_URL) + "/api/collections/readers/auth-with-password";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  StaticJsonDocument<128> doc;
  doc["identity"] = API_AUTH_EMAIL;
  doc["password"] = API_AUTH_PASS;

  String jsonPayload;
  jsonPayload.reserve(128);
  serializeJson(doc, jsonPayload);

  int httpResponseCode = http.POST(jsonPayload);
  String auth_token;
  if (httpResponseCode > 0) {
    String response = http.getString();
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, response);
    if (!error) {
      if (httpResponseCode == 200) {
        auth_token = (const char*)doc["token"];
        beepSuccess();
      } else if (httpResponseCode == 400) {
        // Failed to authenticate
        beepError();
      } 
    } else {
      beepError();
    }
  }

  http.end();
  return auth_token;
}

bool sendAttendanceToBackend(String token) {
  if (WiFi.status() != WL_CONNECTED) {
    sendDeviceStatus("Failure", "WiFi not connected for attendance");
    return false;
  }

  HTTPClient http;
  String url;
  url.reserve(128);
  url = String(API_BASE_URL) + String(API_ENDPOINT_ABSENSI) + "?token=" + token;

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", AUTH_TOKEN);

  int httpResponseCode = http.POST("");
  bool success = false;

  if (httpResponseCode > 0) {
    String response = http.getString();
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, response);

    if (!error) {
      if (httpResponseCode == 200) {
        success = true;
      } else if (httpResponseCode == 400) {
        // Duplicate attendance - not an error, just a duplicate
        beepDuplicate();
        success = false;
      } else if (httpResponseCode == 404) {
        sendDeviceStatus("Failure", "Invalid token - student not found");
      }
    }
  } else {
    char errMsg[64];
    snprintf(errMsg, sizeof(errMsg), "HTTP error: %d", httpResponseCode);
    sendDeviceStatus("Failure", errMsg);
  }

  http.end();
  return success;
}

void sendDeviceStatus(const char* status, const char* message) {
  if (WiFi.status() != WL_CONNECTED) {
    // Serial.print(F("["));
    // Serial.print(status);
    // Serial.print(F("] "));
    // Serial.println(message);
    return;
  }

  HTTPClient http;
  String url;
  url.reserve(100);
  url = String(API_BASE_URL) + String(API_ENDPOINT_DEVICES);

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", AUTH_TOKEN);

  StaticJsonDocument<256> doc;
  doc["device_identifier"] = DEVICE_IDENTIFIER;
  doc["status"] = status;
  doc["message"] = message;

  String jsonPayload;
  jsonPayload.reserve(256);
  serializeJson(doc, jsonPayload);

  int httpResponseCode = http.POST(jsonPayload);

  if (httpResponseCode <= 0) {
    // Serial.print(F("Device status send failed: "));
    // Serial.println(httpResponseCode);
  }

  http.end();
}

void sendDebugLog(const char* message) {
  sendDeviceStatus("Debug", message);
}

void sendHealthPing(unsigned long attendanceCount, unsigned long errorCount) {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  char healthMsg[128];
  snprintf(healthMsg, sizeof(healthMsg),
           "Uptime: %lus | Attendance: %lu | Errors: %lu | RSSI: %ddBm",
           millis() / 1000, attendanceCount, errorCount, WiFi.RSSI());

  sendDeviceStatus("Healthy", healthMsg);
}
