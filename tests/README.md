# Tests

Desktop tests for the math (ratio, calibration table, sun position). These run on a laptop with no ESP32 needed.

## What you need

A C++ compiler that you can run as `g++` from a terminal.

- Mac: run `xcode-select --install` in Terminal
- Windows: install MinGW-w64 (for example `winget install BrechtSanders.WinLibs.POSIX.UCRT`), then use Git Bash

## Run the tests

Run these from the repo root (the `janta-sun-sensor` folder). The program goes in `build/`, which git ignores.

```
mkdir -p build
g++ -std=c++17 -Wall -I firmware/sun_sensor tests/test_calibration.cpp -o build/test_calibration
./build/test_calibration
g++ -std=c++17 -Wall -I firmware/sun_sensor tests/test_rotate_to_zero.cpp -o build/test_rotate_to_zero
./build/test_rotate_to_zero
```

Each test prints `PASS` or `FAIL`, and the last line shows how many failed. The program exits with 0 when everything passes, so the build check can use it later.

## Test files

- `test_calibration.cpp` tests the calibration table and interpolation in `firmware/sun_sensor/calibration.h` (#4)
- `test_rotate_to_zero.cpp` tests turning the panel toward the light with a simulated panel, for `firmware/sun_sensor/rotate_to_zero.h` (#14)
