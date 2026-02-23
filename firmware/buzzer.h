/*
 * Buzzer control module for NFC Attendance System
 * Author: Semuel Julio Tangkuman
 */

#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

// Initialize buzzer
void buzzerInit();

// Generate a tone for specified duration
void buzzerTone(int durationMs);

// Predefined buzzer patterns
void beepSuccess();   // Two short beeps = success
void beepError();     // Three long beeps = error
void beepDuplicate(); // Single medium beep = already recorded

#endif
