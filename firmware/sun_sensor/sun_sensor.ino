// Main file to calibrate and use interpolation to find an angle to move our panel

//Necessary includes

#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif
#include <Stepper.h>

Stepper stepper_motor(stepsPerRevolution, STEPPER_PIN1, STEPPER_PIN2, STEPPER_PIN3, STEPPER_PIN4); // Initilizing stepper motor

void setup() {
  Serial.begin(SERIAL_BAUD);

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
