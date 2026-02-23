/*
 * NFC Reader module for NFC Attendance System
 * Author: Semuel Julio Tangkuman
 */

#ifndef NFC_READER_H
#define NFC_READER_H

#include <Arduino.h>
#include <Adafruit_PN532.h>

// Initialize NFC reader
bool nfcInit(Adafruit_PN532* nfc);

// Read token from HCE card (phone)
String readHCECard(Adafruit_PN532* nfc);

// Read token from MIFARE Classic card
String readMifareCard(Adafruit_PN532* nfc, uint8_t* uid, uint8_t uidLength);

// Utility function to print hex data
void printHex(uint8_t* data, uint8_t len);

#endif
