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

// Stepper pins, currently just placeholders
constexpr int STEPPER_PIN1 = 25;
constexpr int STEPPER_PIN2 = 26;
constexpr int STEPPER_PIN3 = 27;
constexpr int STEPPER_PIN4 = 14;

// bool for if the user wants to make a new table
bool make_table = true;

// Range of what is acceptable before making table
constexpr double EPSILON = 0.01; 
constexpr double target_ratio = 0.0;



// Increment and table size for making the table
constexpr int test_degree_increment = 5; // How many degrees you want for each row in the table
constexpr int sweep_degrees = 80; // How many degrees you want to cover when making a new table
constexpr int tableSize = sweep_degrees / test_degree_increment; // 60 is the total degrees that the panel will spin to make the table.

// Steps per revolution
constexpr int stepsPerRevolution = 200;

// Calibration table array for making new tables
struct calibrationStruct {
  double table_degree;
  double table_ratio;
};
  
calibrationStruct calibrationTable[tableSize];
