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
  BAD_TABLE      // fewer than 2 rows, a NaN row, angles not increasing, or ratios not always rising or always falling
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

  // A NaN row is a reading that was too dark or saturated. Comparisons with NaN are always
  // false, so without this check a NaN row would slip past the checks below
  for (int i = 0; i < count; i++) {
    if (std::isnan(table[i].angle_deg) || std::isnan(table[i].ratio)) {
      return false;
    }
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

// A full sweep has rows we cannot use at the ends: NaN rows where a sensor was too dark,
// and flat or turning-around rows once one sensor leaves the light. This finds the longest
// run of rows in a row that would pass calTableIsValid(), so only those go into the table.
// Writes the run's first row and length, and returns false if no run has at least 2 rows.
inline bool findUsableRows(const CalPoint* table, int count, int& first_out, int& length_out) {
  if (table == nullptr || count < 2) {
    return false;
  }

  int best_first = 0;
  int best_length = 0;
  int run_first = 0;   // first row of the run we are building
  int direction = 0;   // +1 if ratios rise in this run, -1 if they fall, 0 if not known yet

  for (int i = 1; i < count; i++) {
    const CalPoint& prev = table[i - 1];
    const CalPoint& curr = table[i];

    // A NaN row breaks the run. The next run can start on the row after it
    if (std::isnan(curr.angle_deg) || std::isnan(curr.ratio)) {
      run_first = i + 1;
      direction = 0;
      continue;
    }
    // Same for angles that do not go up, a NaN row just before this one, or a repeated ratio
    if (std::isnan(prev.ratio) || curr.angle_deg <= prev.angle_deg || curr.ratio == prev.ratio) {
      run_first = i;
      direction = 0;
      continue;
    }

    int step = curr.ratio > prev.ratio ? 1 : -1;
    if (direction == 0) {
      direction = step;
    } else if (step != direction) {
      // The ratio turned around, so a new run starts at the turning point
      run_first = i - 1;
      direction = step;
    }

    int length = i - run_first + 1;
    if (length > best_length) {
      best_first = run_first;
      best_length = length;
    }
  }

  if (best_length < 2) {
    return false;
  }
  first_out = best_first;
  length_out = best_length;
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
