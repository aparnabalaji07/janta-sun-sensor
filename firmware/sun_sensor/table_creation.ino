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

        // Adding data to table
        calibrationTable[index] = {(float)table_degrees, (float)r};

        // One line per step, in the same {angle, ratio} form as the rows in calibration.h.
        // Keep sweeping even if a reading is invalid. NAN rows mean the sensors were too dark or saturated
        // at that angle, so they print as comments and the log can still be pasted into code
        if (isnan(r)) {
          Serial.print("// {"); Serial.print(table_degrees, 2); Serial.print(", nan},  too dark or saturated\n");
        } else {
          Serial.print("{"); Serial.print(table_degrees, 2); Serial.print(", "); Serial.print(r, 4); Serial.print("},\n");
        }

        // Moving motor for next run and updating index and total_steps
        if (i < sweep_steps) {
          stepMotor(1);
          total_steps += 1;
        }
        index += 1;

        delay(SAMPLE_INTERVAL_MS);
      }

      stepMotor(total_steps * -1);
      printUsableTable();
      make_table = false;
    } else {
      Serial.print("Not within range or sensors are too dark/saturated\n");
    }
  }
}

// After a sweep, prints only the rows that can be used as a table (see findUsableRows() in calibration.h),
// already formatted so they can be copied into calibration.h
void printUsableTable() {
  int first = 0;
  int length = 0;
  if (!findUsableRows(calibrationTable, tableSize, first, length)) {
    Serial.print("// No usable rows. Check the light and the sensor wiring, then run the sweep again\n");
    return;
  }

  Serial.print("// Usable rows: "); Serial.print(calibrationTable[first].angle_deg, 2);
  Serial.print(" to "); Serial.print(calibrationTable[first + length - 1].angle_deg, 2);
  Serial.print(" degrees ("); Serial.print(length); Serial.print(" rows)\n");
  Serial.print("constexpr CalPoint MEASURED_CAL_TABLE[] = {\n");
  for (int i = first; i < first + length; i++) {
    Serial.print("  {"); Serial.print(calibrationTable[i].angle_deg, 2); Serial.print(", ");
    Serial.print(calibrationTable[i].ratio, 4); Serial.print("},\n");
  }
  Serial.print("};\n");
}
