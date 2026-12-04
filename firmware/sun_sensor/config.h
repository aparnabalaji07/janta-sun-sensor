#pragma once

// Sensor pins on the Janta board
constexpr int SENSOR_A_PIN = 14;   // right sensor
constexpr int SENSOR_B_PIN = 12;   // left sensor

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

// Stepper driver pins (TB6600-style driver with PUL/DIR inputs)
constexpr int STEP_PIN = 10;  // PUL on the driver
constexpr int DIR_PIN = 11;   // DIR on the driver

// Wait after each step so the motor can settle before the next one
constexpr unsigned long STEP_DELAY_MS = 20;

// Motor pulses per 1.8 degree step. 1 means the driver's switches are set to full step.
// If the driver is set to microstepping (for example 1/2), set this to match (for example 2)
// 8 matches the driver set to 1600 pulses per turn
constexpr int MICROSTEPS = 8;

// Print the raw averaged A and B readings in updateRatio() for debugging
constexpr bool PRINT_RAW_READINGS = true;

// bool for if the user wants to make a new table
bool make_table = false;

// Range of what is acceptable before making table
constexpr double EPSILON = 0.05; 
constexpr double target_ratio = 0.0;



// Steps per revolution (check the motor datasheet, 200 means 1.8 degrees per step)
constexpr int stepsPerRevolution = 200;
constexpr double DEGREES_PER_STEP = 360.0 / stepsPerRevolution;

// Rotate to zero (#14). It stops when the ratio is within ZERO_BAND of 0
constexpr double ZERO_BAND = 0.05;
constexpr int MAX_STEPS_PER_MOVE = 10;     // 18 degrees at most before checking the sensors again
constexpr int MAX_STEPS_FROM_START = 50;   // 90 degrees each way, so the panel cannot pull on its wires
constexpr int MAX_MOVES = 40;

// Total steps to sweep when making a new table (100 steps = 180 degrees, so -90 to +90)
constexpr int sweep_steps = 100;
constexpr int tableSize = sweep_steps + 1; // +1 so both ends get a row

// Calibration table array for making new tables. Uses the same CalPoint rows as calibration.h,
// so a measured table can go straight into ratioToAngle()
#include "calibration.h"
CalPoint calibrationTable[tableSize];
