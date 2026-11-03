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

// WiFi and time sync (#11). The WiFi name and password go in secrets.h
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 15000;
constexpr unsigned long TIME_SYNC_TIMEOUT_MS = 10000;
constexpr char NTP_SERVER_1[] = "pool.ntp.org";
constexpr char NTP_SERVER_2[] = "time.nist.gov";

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



// Steps per revolution (check the motor datasheet, 200 means 1.8 degrees per step)
constexpr int stepsPerRevolution = 200;
constexpr double DEGREES_PER_STEP = 360.0 / stepsPerRevolution;

// Total steps to sweep when making a new table (100 steps = 180 degrees, so -90 to +90)
constexpr int sweep_steps = 100;
constexpr int tableSize = sweep_steps + 1; // +1 so both ends get a row

// Calibration table array for making new tables
struct calibrationStruct {
  double table_degree;
  double table_ratio;
};
  
calibrationStruct calibrationTable[tableSize];
