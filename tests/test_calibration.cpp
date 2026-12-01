// Desktop tests for the calibration table (issue #4)
// Run from the repo root (see tests/README.md):
//   mkdir -p build
//   g++ -std=c++17 -Wall -I firmware/sun_sensor tests/test_calibration.cpp -o build/test_calibration
//   ./build/test_calibration

#include <cmath>
#include <cstdio>

#include "calibration.h"

int failures = 0;

void check(bool condition, const char* name) {
  if (condition) {
    std::printf("PASS  %s\n", name);
  } else {
    std::printf("FAIL  %s\n", name);
    failures++;
  }
}

bool closeTo(float a, float b) {
  return std::fabs(a - b) < 0.001f;
}

int main() {
  const CalPoint* table = EXAMPLE_CAL_TABLE;
  const int n = EXAMPLE_CAL_TABLE_SIZE;
  float angle = 999.0f;

  // A ratio exactly on a row gives that row's angle
  check(ratioToAngle(table, n, 0.35f, angle) == CalStatus::OK && angle == 15.0f, "ratio on a row");
  check(ratioToAngle(table, n, 0.0f, angle) == CalStatus::OK && angle == 0.0f, "ratio 0 gives 0 degrees");
  check(ratioToAngle(table, n, -0.60f, angle) == CalStatus::OK && angle == -30.0f, "first row");
  check(ratioToAngle(table, n, 0.60f, angle) == CalStatus::OK && angle == 30.0f, "last row");

  // A ratio between rows is interpolated
  // halfway between (0, 0.00) and (15, 0.35) is 0.175 -> 7.5 degrees
  check(ratioToAngle(table, n, 0.175f, angle) == CalStatus::OK && closeTo(angle, 7.5f), "halfway between rows");
  // between (-30, -0.60) and (-15, -0.35): -0.50 is 40% of the way -> -24 degrees
  check(ratioToAngle(table, n, -0.50f, angle) == CalStatus::OK && closeTo(angle, -24.0f), "between negative rows");

  // A ratio outside the table is rejected and angle is left alone
  angle = 999.0f;
  check(ratioToAngle(table, n, 0.61f, angle) == CalStatus::OUT_OF_RANGE, "above last row is OUT_OF_RANGE");
  check(ratioToAngle(table, n, -0.9f, angle) == CalStatus::OUT_OF_RANGE, "below first row is OUT_OF_RANGE");
  check(angle == 999.0f, "angle not changed when OUT_OF_RANGE");
  check(ratioToAngle(table, n, NAN, angle) == CalStatus::OUT_OF_RANGE, "NaN ratio is OUT_OF_RANGE");

  // Ratios that fall as angle rises also work (sensor A and B on the other sides)
  const CalPoint falling[] = {{-20.0f, 0.4f}, {0.0f, 0.0f}, {20.0f, -0.4f}};
  check(ratioToAngle(falling, 3, 0.2f, angle) == CalStatus::OK && closeTo(angle, -10.0f), "falling table interpolates");
  check(ratioToAngle(falling, 3, 0.5f, angle) == CalStatus::OUT_OF_RANGE, "falling table OUT_OF_RANGE");

  // Bad tables are refused instead of giving a wrong angle
  const CalPoint one_row[] = {{0.0f, 0.0f}};
  const CalPoint flat[] = {{-10.0f, -0.2f}, {0.0f, 0.1f}, {10.0f, 0.1f}};
  const CalPoint turns_around[] = {{-10.0f, -0.2f}, {0.0f, 0.1f}, {10.0f, 0.0f}};
  const CalPoint unsorted[] = {{10.0f, 0.2f}, {0.0f, 0.0f}, {20.0f, 0.4f}};
  check(ratioToAngle(one_row, 1, 0.0f, angle) == CalStatus::BAD_TABLE, "one row is BAD_TABLE");
  check(ratioToAngle(nullptr, 0, 0.0f, angle) == CalStatus::BAD_TABLE, "no table is BAD_TABLE");
  check(ratioToAngle(flat, 3, 0.1f, angle) == CalStatus::BAD_TABLE, "repeated ratio is BAD_TABLE");
  check(ratioToAngle(turns_around, 3, 0.05f, angle) == CalStatus::BAD_TABLE, "ratio turning around is BAD_TABLE");
  check(ratioToAngle(unsorted, 3, 0.1f, angle) == CalStatus::BAD_TABLE, "unsorted angles is BAD_TABLE");
  const CalPoint nan_row[] = {{-10.0f, -0.2f}, {0.0f, NAN}, {10.0f, 0.2f}};
  check(ratioToAngle(nan_row, 3, 0.1f, angle) == CalStatus::BAD_TABLE, "NaN row is BAD_TABLE");

  // findUsableRows keeps only the part of a sweep that can be a table
  int first = -1;
  int length = -1;
  // Like a real sweep: dark (NaN) at the left end, rising in the middle, flat at the right end
  const CalPoint sweep[] = {
    {-9.0f, NAN}, {-7.2f, -0.50f}, {-5.4f, -0.30f}, {-3.6f, -0.10f},
    {-1.8f, 0.10f}, {0.0f, 0.30f}, {1.8f, 0.30f}, {3.6f, 0.29f}};
  check(findUsableRows(sweep, 8, first, length) && first == 1 && length == 5, "sweep keeps the rising middle rows");
  check(calTableIsValid(sweep + first, length), "usable rows pass the table check");

  // A NaN in the middle splits the sweep, and the longer side wins
  const CalPoint split[] = {{-3.6f, -0.3f}, {-1.8f, -0.1f}, {0.0f, NAN}, {1.8f, 0.1f}, {3.6f, 0.2f}, {5.4f, 0.3f}};
  check(findUsableRows(split, 6, first, length) && first == 3 && length == 3, "NaN in the middle splits the run");

  // Falling ratios work too (sensor sides swapped)
  const CalPoint falling_sweep[] = {{-1.8f, 0.4f}, {0.0f, 0.0f}, {1.8f, -0.4f}};
  check(findUsableRows(falling_sweep, 3, first, length) && first == 0 && length == 3, "falling sweep is all usable");

  const CalPoint all_dark[] = {{-1.8f, NAN}, {0.0f, NAN}, {1.8f, NAN}};
  check(!findUsableRows(all_dark, 3, first, length), "all NaN sweep has no usable rows");

  std::printf("\n%d failed\n", failures);
  return failures == 0 ? 0 : 1;
}
