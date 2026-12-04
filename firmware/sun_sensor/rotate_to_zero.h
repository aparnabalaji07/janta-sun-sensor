#pragma once

// Decides how far to turn the panel so both sensors read the same (issue #14)
// No Arduino.h here, so this file also compiles in the desktop tests.

#include <cmath>
#include <cstdlib>
#include "calibration.h"

enum class RotateStatus {
  KEEP_MOVING,    // turn the panel by steps_out, then read the sensors again
  OK,             // both sensors read the same, so the panel points at the light
  BAD_READING,    // too dark or saturated, so there is no ratio to follow
  BAD_TABLE,      // the calibration table cannot be used
  NO_ZERO_FOUND   // used every move, or reached the turning limit, without finding the light
};

struct RotateSettings {
  float zero_band;           // a ratio this close to 0 counts as pointing at the light
  float degrees_per_step;
  int max_steps_per_move;    // turn a little at a time, then check the sensors again
  int max_steps_from_start;  // never turn further than this from where the panel started
  int max_moves;
};

// What the loop remembers between moves
struct RotateState {
  int moves = 0;
  int steps_from_start = 0;
  int direction = 1;         // flips to -1 if the first move made things worse
  float last_ratio = NAN;
  int last_steps = 0;
  int step_limit = 0;        // smaller limit once the panel has turned past the light, 0 means not yet
};

// Picks the next move from the current ratio. Writes 0 to steps_out unless it returns KEEP_MOVING.
inline RotateStatus nextMove(const CalPoint* table, int count, const RotateSettings& settings,
                             float ratio, RotateState& state, int& steps_out) {
  steps_out = 0;

  if (std::isnan(ratio)) {
    return RotateStatus::BAD_READING;
  }
  if (std::fabs(ratio) <= settings.zero_band) {
    return RotateStatus::OK;
  }

  // The other sensor is brighter now, so the last move went past the light. Take smaller moves from
  // here so the panel does not swing back and forth. After a single step it cannot get any closer
  if (ratio * state.last_ratio < 0) {
    if (std::abs(state.last_steps) <= 1) {
      return RotateStatus::OK;
    }
    state.step_limit = std::abs(state.last_steps) / 2;
  }

  if (state.moves >= settings.max_moves) {
    return RotateStatus::NO_ZERO_FOUND;
  }

  // The same sensor is still brighter and by a clearly larger amount, so the panel is turning
  // away from the light. This happens if the motor or the sensors are wired the other way around
  bool same_side = ratio * state.last_ratio > 0;
  if (same_side && std::fabs(ratio) > std::fabs(state.last_ratio) + settings.zero_band) {
    state.direction = -state.direction;
  }
  state.last_ratio = ratio;

  // Where the table says both sensors read the same
  float zero_angle = 0;
  if (ratioToAngle(table, count, 0.0f, zero_angle) != CalStatus::OK) {
    return RotateStatus::BAD_TABLE;
  }

  // Where the table says the panel is now. Past the end of the table we only know which side
  // the light is on, so use that end and check again after the move
  float angle = 0;
  if (ratioToAngle(table, count, ratio, angle) != CalStatus::OK) {
    const CalPoint& first = table[0];
    const CalPoint& last = table[count - 1];
    angle = std::fabs(ratio - first.ratio) < std::fabs(ratio - last.ratio) ? first.angle_deg : last.angle_deg;
  }

  float degrees_to_turn = zero_angle - angle;
  int steps = (int)std::lround(degrees_to_turn / settings.degrees_per_step);
  if (steps == 0) {
    steps = degrees_to_turn > 0 ? 1 : -1;   // less than one step away, but not inside the zero band yet
  }
  steps *= state.direction;

  int limit = state.step_limit > 0 ? state.step_limit : settings.max_steps_per_move;
  if (steps > limit) steps = limit;
  if (steps < -limit) steps = -limit;

  // Stop at the turning limit so the panel cannot pull on its wires
  int target = state.steps_from_start + steps;
  if (target > settings.max_steps_from_start) target = settings.max_steps_from_start;
  if (target < -settings.max_steps_from_start) target = -settings.max_steps_from_start;
  steps = target - state.steps_from_start;
  if (steps == 0) {
    return RotateStatus::NO_ZERO_FOUND;
  }

  state.moves += 1;
  state.steps_from_start = target;
  state.last_steps = steps;
  steps_out = steps;
  return RotateStatus::KEEP_MOVING;
}
