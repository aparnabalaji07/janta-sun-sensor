// Normalized Differential Ratio of 2 Photodiodes to Eliminate Everything but Intensity

#include "config.h"
#include "../../test-data/test_cases.h"

void setup() {
  Serial.begin(SERIAL_BAUD);


  // Checking if the user wants to run test cases and running them based on logic I already wrote :)
  if(RATIO_RUN_TESTCASES == true) {
    
    for(int i = 0; i < TOTAL_TEST_CASES; i++) {
      double left = RATIO_TESTCASE[i].left;
      double right = RATIO_TESTCASE[i].right;
      double ratio = 0.0;

      String state_of_sensors;

      if (left <= LOWER_THRESHOLD || right <= LOWER_THRESHOLD) {
        //
        state_of_sensors = "TOO_DARK";
        //
      } else if (left >= HIGHER_THRESHOLD || right >= HIGHER_THRESHOLD) {
        //
        state_of_sensors = "SATURATED";
        //
      } else{
        //
        state_of_sensors = "NORMAL";
        //
      }

      if(state_of_sensors == "NORMAL") {
        ratio = (left - right) / (right + left);
      }

      // The ratio is from -100 to 100, the closer to 0 it is the closer to the sun our sensors are.
      Serial.print("Test Case: "); Serial.print(i);
      Serial.print(" Left: "); Serial.print(left);
      Serial.print(" Right: "); Serial.print(right);
      Serial.print(" State: "); Serial.print(state_of_sensors);
      Serial.print(" Ratio: "); Serial.print((ratio * 100), 3); Serial.print("\n\n");
    }
  }
}


// Looping through logic to get a constantly updating output of our ratio, will likely need to change this later so other files can access the ratio

void loop() {
  double left = analogRead(SENSOR_A_PIN);    // Input data from left sensor
  double right = analogRead(SENSOR_B_PIN);  // Input data from right sensor

  double ratio = 0.0;

  String state_of_sensors;

  // Checking thresholds for sensor errors

  // the TOO_DARK code block will also catch any divide by 0 errors so we don't need to worry to much about it.
  if (left <= LOWER_THRESHOLD || right <= LOWER_THRESHOLD) {
    //
    state_of_sensors = "TOO_DARK";
    //
  } else if (left >= HIGHER_THRESHOLD || right >= HIGHER_THRESHOLD) {
    //
    state_of_sensors = "SATURATED";
    //
  } else{
    //
    state_of_sensors = "NORMAL";
    //
  }
  // Taking the normalized ratio of our sensor data, when ratio is positive that means left is brighter, when it's negative that means right is brighter
  if(state_of_sensors == "NORMAL") {
    ratio = (left - right) / (right + left);
  }

  Serial.print("Left: "); Serial.print(left);
  Serial.print("\nRight: "); Serial.print(right);
  Serial.print("\nState: "); Serial.print(state_of_sensors);
  Serial.print("\nRatio: "); Serial.print(ratio);

  delay(SAMPLE_INTERVAL_MS);
}