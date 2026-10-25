// Main file to calibrate and use interpolation to find an angle to move our panel

//Necessary includes

#include "config.h"
#if __has_include("test_cases.h")
  #include "test_cases.h"
#else
  #include "../../test-data/test_cases.h"
#endif
#include <Stepper.h>


void setup() {
  Serial.begin(SERIAL_BAUD);

  // Initilizing stepper motor
  int test_stepper_rpm = 3;
  Stepper stepper_motor(stepsPerRevolution, STEPPER_PIN1, STEPPER_PIN2, STEPPER_PIN3, STEPPER_PIN4);
  stepper_motor.setSpeed(test_stepper_rpm);
  

  // Asking if the user wants to make a new table for interpolation
  if(make_table == true) {
    double r = updateRatio(); // Running function to get current ratio
    
    // Checking if our ratio is with the range of epsilon(in config.h) of our target ratio(0.0)
    if(fabs(r - target_ratio) <= EPSILON) {

      // Setting up the index and formatting for our table
      int index;
      Serial.print("Calibration table: \n");

      // Getting the number of steps in each increment and initilizing total steps
      double steps = round((stepsPerRevolution / 360.0) * test_degree_increment);
      double total_steps = 0.0;

      // Incrementing through first 90 degrees (Past 90 or -90 and the sensors will likely be to dark)
      for(int i = 0; i < 90; i += test_degree_increment) {

        // Table degrees is taking the actual degree from our total steps instead of just the intended degree
        double table_degrees = (total_steps * 360 / stepsPerRevolution);
        r = updateRatio();

        // Adding data to table
        calibrationTable[index] = {r, table_degrees};

        // Moving motor for next run and updating index and total_steps
        stepper_motor.step(steps);
        index += 1;
        total_steps += steps;

        Serial.print("{"); Serial.print(calibrationTable[index].table_ratio, 4); Serial.print(", ");   
        Serial.print(calibrationTable[index].table_degree, 2); Serial.print("},\n");
        delay(400);
      }

      // Resetting back to 0 degrees
      stepper_motor.step(total_steps * -1);
      total_steps = 0.0;

      // Repeating the same process til -90 degrees
      for(int i = 0; i > -90; i -= test_degree_increment) {
        double table_degrees = total_steps * 360 / stepsPerRevolution;
        r = updateRatio();
        calibrationTable[index] = {r, table_degrees};

        stepper_motor.step(steps * -1);
        index += 1;
        total_steps -= steps;

        Serial.print("{"); Serial.print(calibrationTable[index].table_ratio, 4); Serial.print(", ");   
        Serial.print(calibrationTable[index].table_degree, 2); Serial.print("},\n");
        delay(400);
      }

      stepper_motor.step(total_steps * -1);
    }
  } else {
    Serial.print("Not within range or sensors are too dark/saturated");
  }
}

// THIS IS ONLY THE CODE TO MAKE NEW DATA TABLES, INTERPOLATION WILL BE ADDED SOON ( BY WHOEVER IS READING THIS HOPEFULLY <3333 ) !!

void loop() {
  Serial.print("Ratio: "); Serial.print(updateRatio());
  Serial.print("More Coming Soon :)");
  delay(SAMPLE_INTERVAL_MS);
}
