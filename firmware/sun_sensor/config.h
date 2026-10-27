#pragma once

// Sensor pins on esp32
constexpr int SENSOR_A_PIN = 34;
constexpr int SENSOR_B_PIN = 35;

// Serial baud rate
constexpr int SERIAL_BAUD = 115200;

// Sensor sampling
constexpr unsigned long SAMPLE_INTERVAL_MS = 100;
constexpr int ADC_SAMPLES = 10;

// Stability detection
constexpr unsigned long STEADY_TIME_MS = 1000;

// Thesholds to check if sensors values are valid
constexpr int LOWER_THRESHOLD = 200;   
constexpr int HIGHER_THRESHOLD = 3900;

// Stepper pins
constexpr int STEPPER_PIN1 = 1;
constexpr int STEPPER_PIN2 = 2;
constexpr int STEPPER_PIN3 = 3;
constexpr int STEPPER_PIN4 = 4;

// bool for if the user wants to make a new table
constexpr bool make_table = true;

// Range of what is acceptable before making table
constexpr double EPSILON = 0.01; 
constexpr double target_ratio = 0.0;

// Increment and table size for making the table
constexpr int test_degree_increment = 1;
constexpr int tableSize = 180 / test_degree_increment;

// Steps per revolution
constexpr int stepsPerRevolution = 0;

// Calibration table array for making new tables
struct calibrationStruct {
  double table_degree;
  double table_ratio;
};
  
calibrationStruct calibrationTable[tableSize];
