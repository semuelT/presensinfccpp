/*
 * Buzzer control module implementation
 * Author: Semuel Julio Tangkuman
 */

#include "buzzer.h"
#include "config.h"

void buzzerInit() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerTone(150);
}

void buzzerTone(int durationMs) {
  // Generate ~2kHz frequency by toggling every 250us
  unsigned long cycles = durationMs * 2;
  for (unsigned long i = 0; i < cycles; i++) {
    digitalWrite(BUZZER_PIN, LOW);  // Activate
    delayMicroseconds(100);
    digitalWrite(BUZZER_PIN, HIGH);  // Deactivate
    delayMicroseconds(100);
  }
}

void beepSuccess() {
  // Two short beeps = success
  buzzerTone(150);
  delay(80);
  buzzerTone(150);
  delay(50);
}

void beepError() {
  // Three long beeps = error
  for (int i = 0; i < BEEP_ERROR_COUNT; i++) {
    buzzerTone(400);
    delay(150);
  }
}

void beepDuplicate() {
  // Single medium beep = already recorded
  buzzerTone(300);
  delay(50);
}
