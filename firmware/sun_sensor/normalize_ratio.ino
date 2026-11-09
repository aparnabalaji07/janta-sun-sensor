// Normalized differential ratio of 2 photodiodes. Cancels out overall brightness so only the direction of the light is left
#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif

// Making these variables global so other .ino files can access it

double ratio = 0.0;
String state_of_sensors;

// Helper function that reads a pin ADC_SAMPLES times and returns the average
double readAveraged(int pin) {
  long sum = 0;
  for (int i = 0; i < ADC_SAMPLES; i++) {
    sum += analogRead(pin);
    delayMicroseconds(200);   // tiny gap so the samples aren't back-to-back
  }
  return (double)sum / ADC_SAMPLES;
}


void testRatio() {
  // Checking if the user wants to run test cases and running them based on logic I already wrote :)
  if(RATIO_RUN_TESTCASES == true) {
    
    for(int i = 0; i < TOTAL_TEST_CASES; i++) {
      double left = RATIO_TESTCASE[i].left;
      double right = RATIO_TESTCASE[i].right;
      double test_ratio = NAN;

      String test_state_of_sensors;

      if (left <= LOWER_THRESHOLD || right <= LOWER_THRESHOLD) {
        //
        test_state_of_sensors = "TOO_DARK";
        //
      } else if (left >= HIGHER_THRESHOLD || right >= HIGHER_THRESHOLD) {
        //
        test_state_of_sensors = "SATURATED";
        //
      } else{
        //
        test_state_of_sensors = "NORMAL";
        //
      }

      if(test_state_of_sensors == "NORMAL") {
        test_ratio = (right - left) / (right + left); // (A - B)/(A + B), positive means right is brighter
      }

      // The ratio is from -100 to 100, the closer to 0 it is the closer to the sun our sensors are.
      Serial.print("Test Case: "); Serial.print(i);
      Serial.print(" Left: "); Serial.print(left);
      Serial.print(" Right: "); Serial.print(right);
      Serial.print(" State: "); Serial.print(test_state_of_sensors);
      Serial.print(" Ratio: "); Serial.print((test_ratio * 100), 3); Serial.print("\n\n");
    }
  }
}


double updateRatio() {
  double right = readAveraged(SENSOR_A_PIN);    // Input data from right sensor
  double left = readAveraged(SENSOR_B_PIN);  // Input data from left sensor

  if (PRINT_RAW_READINGS) {
    Serial.print("Raw A (right): "); Serial.print(right);
    Serial.print(" Raw B (left): "); Serial.print(left);
    Serial.print(" (LOWER_THRESHOLD: "); Serial.print(LOWER_THRESHOLD); Serial.print(")\n");
  }

  // Checking thresholds for sensor errors

  // the TOO_DARK code block will also catch any divide by 0 errors so we don't need to worry to much about it.
  if (left <= LOWER_THRESHOLD || right <= LOWER_THRESHOLD) {
    //
    state_of_sensors = "TOO_DARK";
    ratio = NAN;
    //
  } else if (left >= HIGHER_THRESHOLD || right >= HIGHER_THRESHOLD) {
    //
    state_of_sensors = "SATURATED";
    ratio = NAN;
    //
  } else{
    //
    state_of_sensors = "NORMAL";
    //
  }

  // Normalized ratio (A - B)/(A + B). Positive means the right side is brighter, negative means the left side is brighter
  if(state_of_sensors == "NORMAL") {
    ratio = (right - left) / (right + left);
  }

  return ratio;
}