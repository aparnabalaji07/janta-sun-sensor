// Connects to WiFi and gets the correct UTC time from the internet (NTP), since the ESP32 has no clock of its own (#11)

#include <WiFi.h>
#include <time.h>
#include "config.h"
#if __has_include("secrets.h")
  #include "secrets.h"
  constexpr bool HAS_WIFI_SECRETS = true;
#else
  #include "secrets.example.h"   // fake values so the build check can compile without secrets.h
  constexpr bool HAS_WIFI_SECRETS = false;
#endif

// Any time before this is the ESP32's default clock (it starts at 1970), so the sync has not finished yet
constexpr time_t EARLIEST_VALID_TIME = 1700000000;   // November 2023

// Tries to join the WiFi network in secrets.h. Returns true if connected before the timeout
bool connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi \""); Serial.print(WIFI_SSID); Serial.print("\"");

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_CONNECT_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected. Check the name and password in secrets.h");
    return false;
  }
  Serial.print("WiFi connected, IP address "); Serial.println(WiFi.localIP());
  return true;
}

// True once the clock has been set from the internet
bool timeIsValid() {
  return time(nullptr) > EARLIEST_VALID_TIME;
}

// Asks the NTP servers for the time and waits until the clock is set. Returns true on success
bool syncTime() {
  configTime(0, 0, NTP_SERVER_1, NTP_SERVER_2);   // offsets of 0 keep the clock in UTC

  unsigned long start = millis();
  while (!timeIsValid() && millis() - start < TIME_SYNC_TIMEOUT_MS) {
    delay(200);
  }
  if (!timeIsValid()) {
    Serial.println("Time sync failed. No reply from the NTP servers");
    return false;
  }
  return true;
}

// Writes the current UTC time like 2026-11-02T18:30:00Z (the format in docs/json-format.md)
// Returns false and writes nothing useful if the time has not been synced yet
bool getUtcTimeString(char* buffer, size_t size) {
  if (!timeIsValid()) {
    return false;
  }
  time_t now = time(nullptr);
  struct tm utc;
  gmtime_r(&now, &utc);
  strftime(buffer, size, "%Y-%m-%dT%H:%M:%SZ", &utc);
  return true;
}

// The sensor pins (12 and 14 on the Janta board) share hardware with WiFi, so readings fail while WiFi is on.
// The ESP32 keeps counting time after a sync, so we only need WiFi for a moment at startup
void turnOffWiFi() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

// Startup step: connect, sync, print the UTC time so we can check it is correct, then turn WiFi off
void setupWiFiTime() {
  if (!HAS_WIFI_SECRETS) {
    Serial.println("No secrets.h, skipping WiFi. Running without the correct time");
    return;
  }

  if (!connectWiFi() || !syncTime()) {
    Serial.println("Running without the correct time");
    turnOffWiFi();
    return;
  }
  char utcTime[25];
  getUtcTimeString(utcTime, sizeof(utcTime));
  Serial.print("UTC time: "); Serial.println(utcTime);
  turnOffWiFi();
}
