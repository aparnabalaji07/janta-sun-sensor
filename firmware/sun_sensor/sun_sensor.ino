// Janta Power sun sensor
// Starter sketch so build check has something to compile.
// Code will get added through PRs linked to issues.

#include "config.h"
#include "calibration.h"


void setup() {
  Serial.begin(SERIAL_BAUD);
  Serial.println("Janta sun sensor starting");
}

void loop() {
}
