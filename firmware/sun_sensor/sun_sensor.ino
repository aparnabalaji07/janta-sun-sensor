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
  // Connect to WiFi and get the UTC time (wifi_time.ino)
  setupWiFiTime();

  // Initilizing stepper motor
  int test_stepper_rpm = 3;
  stepper_motor.setSpeed(test_stepper_rpm);

  testRatio();
}

void loop() {
  make_table_function();

  Serial.print("Ratio: "); Serial.print(updateRatio()); Serial.print("\n");
  delay(SAMPLE_INTERVAL_MS);
}

// Moves the motor by a number of steps. Positive and negative steps turn opposite ways.
void stepMotor(int steps) {
  digitalWrite(DIR_PIN, steps >= 0 ? HIGH : LOW);
  delayMicroseconds(10);  // give the driver time to see the new direction

  for (int i = 0; i < abs(steps); i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(500);
    digitalWrite(STEP_PIN, LOW);
    delay(STEP_DELAY_MS);
  }
}
