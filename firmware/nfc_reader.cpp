/*
 * NFC Reader module implementation
 * Author: Semuel Julio Tangkuman
 */

#include "nfc_reader.h"
#include "config.h"

bool nfcInit(Adafruit_PN532* nfc) {
  nfc->begin();
  
  uint32_t versiondata = nfc->getFirmwareVersion();
  if (!versiondata) {
    // Serial.println(F("PN532 not found"));
    return false;
  }
  
  // Serial.print(F("Found chip PN5"));
  // Serial.print((versiondata >> 24) & 0xFF, HEX);
  // Serial.print(F(" Firmware ver. "));
  // Serial.print((versiondata >> 16) & 0xFF, DEC);
  // Serial.print('.');
  // Serial.println((versiondata >> 8) & 0xFF, DEC);
  
  // Configure PN532 for reading tags
  nfc->SAMConfig();
  
  return true;
}

String readHCECard(Adafruit_PN532* nfc) {
  bool success;
  uint8_t response[64];
  uint8_t responseLength = sizeof(response);

  success = nfc->inListPassiveTarget();
  if (!success) {
    return "";
  }

  // Build SELECT AID APDU
  uint8_t selectApdu[15];
  selectApdu[0] = 0x00;  // CLA
  selectApdu[1] = 0xA4;  // INS (SELECT)
  selectApdu[2] = 0x04;  // P1 (Select by DF name)
  selectApdu[3] = 0x00;  // P2
  selectApdu[4] = HCE_AID_LEN;
  memcpy(&selectApdu[5], HCE_AID, HCE_AID_LEN);
  selectApdu[5 + HCE_AID_LEN] = 0x00;  // Le

  uint8_t selectApduLen = 6 + HCE_AID_LEN;

  responseLength = sizeof(response);
  success = nfc->inDataExchange(selectApdu, selectApduLen, response, &responseLength);

  if (!success || responseLength < 2) {
    return "";
  }

  uint8_t sw1 = response[responseLength - 2];
  uint8_t sw2 = response[responseLength - 1];

  if (sw1 != 0x90 || sw2 != 0x00) {
    return "";
  }

  // Extract token from response
  String token = "";
  for (uint8_t i = 0; i < responseLength - 2; i++) {
    char c = (char)response[i];
    if (c >= 0x20 && c <= 0x7E) {
      token += c;
    }
  }

  // If empty, try READ BINARY
  if (token.length() == 0) {
    uint8_t readApdu[] = { 0x00, 0xB0, 0x00, 0x00, 0x40 };
    responseLength = sizeof(response);

    success = nfc->inDataExchange(readApdu, sizeof(readApdu), response, &responseLength);

    if (success && responseLength > 2) {
      sw1 = response[responseLength - 2];
      sw2 = response[responseLength - 1];

      if (sw1 == 0x90 && sw2 == 0x00) {
        for (uint8_t i = 0; i < responseLength - 2; i++) {
          char c = (char)response[i];
          if (c >= 0x20 && c <= 0x7E) {
            token += c;
          }
        }
      }
    }
  }

  token.trim();
  return token;
}