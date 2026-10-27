// File to make new table for calibration

#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif

#include <Stepper.h>

void make_table_function() {
  // Asking if the user wants to make a new table for interpolation
  if(make_table == true) {
    double r = updateRatio(); // Running function to get current ratio
    
    // Checking if our ratio is with the range of epsilon(in config.h) of our target ratio(0.0)
    if(fabs(r - target_ratio) <= EPSILON) {

      // Setting up the index and formatting for our table
      int index = 0;
      Serial.print("Calibration table: \n");

      // Getting the number of steps in each increment and initilizing total steps
      double steps = round((stepsPerRevolution / 360.0) * test_degree_increment);
      double initlizing_steps = round((stepsPerRevolution / 360.0) * (-1 * sweep_degrees));
      double total_steps = initlizing_steps;

      stepper_motor.step(initlizing_steps);

      // Incrementing through first 90 degrees (Past 90 or -90 and the sensors will likely be to dark)
      for(int i = 0; i < sweep_degrees; i += test_degree_increment) {

        // Table degrees is taking the actual degree from our total steps instead of just the intended degree
        double table_degrees = (total_steps * (360.0 / stepsPerRevolution));
        r = updateRatio();

        // Adding data to table
        calibrationTable[index] = {table_degrees, r};

        Serial.print("{"); Serial.print(calibrationTable[index].table_degree, 2); Serial.print(", ");   
        Serial.print(calibrationTable[index].table_ratio, 4); Serial.print("},\n");

        // Moving motor for next run and updating index and total_steps
        stepper_motor.step(steps);
        index += 1;
        total_steps += steps;

        delay(SAMPLE_INTERVAL_MS);
      }

      stepper_motor.step(total_steps * -1);
      make_table = false;
    } else {
      Serial.print("Not within range or sensors are too dark/saturated\n");
    }
  }
}
