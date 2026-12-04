// Main file to calibrate and use interpolation to find an angle to move our panel

//Necessary includes

#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif

void setup() {
  Serial.begin(SERIAL_BAUD);

  // Stepper driver pins
    pinMode(STEP_PIN, OUTPUT);
    pinMode(DIR_PIN, OUTPUT);
  

  // Get the UTC time over WiFi, then turn WiFi off so the sensor pins can read (wifi_time.ino)
  setupWiFiTime();

  testRatio();
}

void loop() {
  make_table_function();

  // Type z in the Serial Monitor to turn the panel toward the light (rotate_to_zero.ino)
  if (Serial.available() && Serial.read() == 'z') {
    rotateToZero();
  }

  Serial.print("Ratio: "); Serial.print(updateRatio()); Serial.print("\n");
  delay(SAMPLE_INTERVAL_MS);
}

// Moves the motor by a number of steps. Positive and negative steps turn opposite ways.
void stepMotor(int steps) {
  digitalWrite(DIR_PIN, steps >= 0 ? HIGH : LOW);
  delayMicroseconds(10);  // give the driver time to see the new direction

  for (int i = 0; i < abs(steps) * MICROSTEPS; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(500);
    digitalWrite(STEP_PIN, LOW);
    delay(STEP_DELAY_MS);
  }
}
