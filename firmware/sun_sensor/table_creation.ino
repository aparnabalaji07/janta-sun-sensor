// File to make new table for calibration

#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif

void make_table_function() {
  // Asking if the user wants to make a new table for interpolation
  if(make_table == true) {
    double r = updateRatio(state_of_sensors); // Running function to get current ratio
    int total_steps = 0;
    
    // Checking if our ratio is with the range of epsilon(in config.h) of our target ratio(0.0)
    if(fabs(r - target_ratio) <= EPSILON) {
      // Setting up the index and formatting for our table
      int index = 0;
      Serial.print("Calibration table: \n");

      // Start half the sweep to one side so the table is centered on the sun
      total_steps = -sweep_steps / 2;
      stepMotor(total_steps);
         delay(SAMPLE_INTERVAL_MS);
         
      // Move one step at a time from -90 to +90 degrees and record the ratio at each step
      for(int i = 0; i <= sweep_steps; i++) {

        // Angle of this row, based on how many steps we are from the start
        double table_degrees = total_steps * DEGREES_PER_STEP;
        r = updateRatio(state_of_sensors);

        // Keep sweeping even if a reading is invalid. NAN rows mean the sensors were too dark or saturated at that angle
        if (isnan(r)) {
          Serial.print("Warning: invalid reading at "); Serial.print(table_degrees); Serial.print(" degrees\n");
        }

        // Adding data to table
        calibrationTable[index] = {table_degrees, r};

        Serial.print("{"); Serial.print(calibrationTable[index].table_degree, 2); Serial.print(", ");   
        Serial.print(calibrationTable[index].table_ratio, 4); Serial.print("},\n");

        // Moving motor for next run and updating index and total_steps
        if (i < sweep_steps) {
          stepMotor(1);
          total_steps += 1;
        }
        index += 1;

        delay(SAMPLE_INTERVAL_MS);
      }

      stepMotor(total_steps * -1);
      make_table = false;
    } else {
      Serial.print("Not within range or sensors are too dark/saturated\n");
    }
  }
}
