#pragma once

// Calibration table and interpolation (issue #4)
// Turns a light ratio into an angle using measured (angle, ratio) points.
// No Arduino.h here, so this file also compiles in the desktop tests.

#include <cmath>

// One measured point: at this panel angle, the sensors gave this ratio
struct CalPoint {
  float angle_deg;
  float ratio;
};

enum class CalStatus {
  OK,
  OUT_OF_RANGE,  // ratio is past the first or last row, so we do not guess
  BAD_TABLE      // fewer than 2 rows, angles not increasing, or ratios not always rising or always falling
};

// Made-up example rows. Real ones come from issue #10.
// Rows are sorted by angle. Ratio must change the same direction on every row.
constexpr CalPoint EXAMPLE_CAL_TABLE[] = {
  {-30.0f, -0.60f},
  {-15.0f, -0.35f},
  {  0.0f,  0.00f},
  { 15.0f,  0.35f},
  { 30.0f,  0.60f},
};
constexpr int EXAMPLE_CAL_TABLE_SIZE = sizeof(EXAMPLE_CAL_TABLE) / sizeof(EXAMPLE_CAL_TABLE[0]);

// Checks that the table can be used. Ratios may go up or down with angle
// (that depends on which side is sensor A), but they must never repeat or turn around,
// otherwise one ratio would match two different angles.
inline bool calTableIsValid(const CalPoint* table, int count) {
  if (table == nullptr || count < 2) {
    return false;
  }

  bool rising = table[1].ratio > table[0].ratio;

  for (int i = 0; i < count - 1; i++) {
    if (table[i + 1].angle_deg <= table[i].angle_deg) {
      return false;
    }
    if (rising && table[i + 1].ratio <= table[i].ratio) {
      return false;
    }
    if (!rising && table[i + 1].ratio >= table[i].ratio) {
      return false;
    }
  }
  return true;
}

// Finds the angle for a ratio. Writes the answer to angle_out only when it returns OK.
inline CalStatus ratioToAngle(const CalPoint* table, int count, float ratio, float& angle_out) {
  if (!calTableIsValid(table, count)) {
    return CalStatus::BAD_TABLE;
  }
  if (std::isnan(ratio)) {
    return CalStatus::OUT_OF_RANGE;
  }

  for (int i = 0; i < count - 1; i++) {
    float r1 = table[i].ratio;
    float r2 = table[i + 1].ratio;
    float a1 = table[i].angle_deg;
    float a2 = table[i + 1].angle_deg;

    // Return exact rows directly so a ratio on a row gives that row's angle exactly
    if (ratio == r1) {
      angle_out = a1;
      return CalStatus::OK;
    }
    if (ratio == r2) {
      angle_out = a2;
      return CalStatus::OK;
    }

    // Is the ratio between these two rows? Works whether ratios rise or fall.
    bool between = (r1 < ratio && ratio < r2) || (r2 < ratio && ratio < r1);
    if (between) {
      angle_out = a1 + (ratio - r1) / (r2 - r1) * (a2 - a1);
      return CalStatus::OK;
    }
  }

  return CalStatus::OUT_OF_RANGE;
}
