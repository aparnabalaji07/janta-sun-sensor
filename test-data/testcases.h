#pragma once

constexpr bool RATIO_RUN_TESTCASES = true; 

constexpr int TOTAL_TEST_CASES = 11;

struct RatioTestCaseStruct {
  double left;
  double right;
};

const RatioTestCaseStruct RATIO_TESTCASE[TOTAL_TEST_CASES] = {
    {45.0,   30.0},  
    {180.0,  190.0}, 
    {800.0,  2200.0},
    {2500.0, 1100.0}, 
    {1850.0, 1850.0}, 
    {2100.0, 2105.0}, 
    {3950.0, 3200.0}, 
    {3400.0, 4010.0}, 
    {4095.0, 4095.0},
    {1500.0, 1530.0}, 
    {0.0,    4095.0}
};
