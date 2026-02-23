/*
 * Backend API module for NFC Attendance System
 * Author: Semuel Julio Tangkuman
 */

#ifndef BACKEND_API_H
#define BACKEND_API_H

#include <Arduino.h>

// Authenticate the reader
String authenticateWithEmail();

// Send attendance record to backend
// Returns: true if successful, false if error or duplicate
bool sendAttendanceToBackend(String token);

// Send device status to backend
void sendDeviceStatus(const char* status, const char* message);

// Send debug log to backend
void sendDebugLog(const char* message);

// Send health ping with device statistics
void sendHealthPing(unsigned long attendanceCount, unsigned long errorCount);

#endif
