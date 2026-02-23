/*
 * Configuration implementation file for NFC Attendance System
 * Author: Semuel Julio Tangkuman
 */

#include "config.h"
#include <Arduino.h>

// WiFi Configuration
const char* WIFI_SSID = "samT";
const char* WIFI_PASSWORD = "";

// Backend API Configuration
const char* API_BASE_URL = "https://verbose-eureka-5g4qr5vwwwqwcvj7j-8090.app.github.dev";
const char* API_ENDPOINT_ABSENSI = "/api/absensi";
const char* API_ENDPOINT_DEVICES = "/api/collections/devices/records";
const char* API_AUTH_EMAIL = "jane@lily.com";
const char* API_AUTH_PASS = "devicetestpass";
String AUTH_TOKEN = "";

// Device Identification
const char* DEVICE_IDENTIFIER = "NFC-Reader-01";

// HCE Configuration - Custom AID F0010203040506
const uint8_t HCE_AID[] = { 0xF0, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06 };
const uint8_t HCE_AID_LEN = 7;

// MIFARE default key
uint8_t MIFARE_KEY_A[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
