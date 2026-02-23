/*
 * Configuration file for NFC Attendance System
 * Author: Semuel Julio Tangkuman
 */

#include <cstdint>
#include <Arduino.h>
#ifndef CONFIG_H
#define CONFIG_H

// ========== WiFi Configuration ==========
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// ========== Backend API Configuration ==========
extern const char* API_BASE_URL;
extern const char* API_ENDPOINT_ABSENSI;
extern const char* API_ENDPOINT_DEVICES;
extern const char* API_AUTH_EMAIL;
extern const char* API_AUTH_PASS;
extern String AUTH_TOKEN;

// ========== Device Identification ==========
extern const char* DEVICE_IDENTIFIER;

// ========== Status Ping Configuration ==========
#define PING_INTERVAL_MS 60000     // Send health ping every 60 seconds
#define WIFI_CHECK_INTERVAL 30000  // Check WiFi every 30 seconds

// ========== Hardware Pin Configuration ==========
#define PN532_SDA 8
#define PN532_SCL 9
#define PN532_IRQ -1
#define PN532_RESET -1
#define BUZZER_PIN 6

// ========== HCE Configuration ==========
extern const uint8_t HCE_AID[];
extern const uint8_t HCE_AID_LEN;

// ========== Buzzer Patterns ==========
#define BEEP_ERROR_COUNT 3

#endif
