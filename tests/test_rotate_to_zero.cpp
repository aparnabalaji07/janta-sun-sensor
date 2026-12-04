// Desktop tests for rotate to zero (issue #14), using a simulated panel and light
// Run from the repo root (see tests/README.md):
//   mkdir -p build
//   g++ -std=c++17 -Wall -I firmware/sun_sensor tests/test_rotate_to_zero.cpp -o build/test_rotate_to_zero
//   ./build/test_rotate_to_zero

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "rotate_to_zero.h"

int failures = 0;

void check(bool condition, const char* name) {
  std::printf("%s  %s\n", condition ? "PASS" : "FAIL", name);
  if (!condition) {
    failures++;
  }
}

const RotateSettings SETTINGS = {0.05f, 1.8f, 10, 50, 40};

struct SimResult {
  RotateStatus status;
  float final_angle;
  int furthest_steps;
};

// Runs the same loop as rotate_to_zero.ino on a pretend panel.
// slope is how much the real ratio changes per degree, which does not have to match the table.
// motor is -1 if the motor turns the opposite way from what the code expects.
// dark_after_moves blocks the light after that many moves (-1 means never).
SimResult simulate(float start_angle, float slope, int motor, int dark_after_moves = -1) {
  RotateState state;
  float angle = start_angle;
  int furthest = 0;
  while (true) {
    float ratio = std::max(-0.9f, std::min(0.9f, slope * angle));
    if (dark_after_moves >= 0 && state.moves >= dark_after_moves) {
      ratio = NAN;
    }
    int steps = 0;
    RotateStatus status = nextMove(EXAMPLE_CAL_TABLE, EXAMPLE_CAL_TABLE_SIZE, SETTINGS, ratio, state, steps);
    angle += motor * steps * SETTINGS.degrees_per_step;
    furthest = std::max(furthest, std::abs(state.steps_from_start));
    if (status != RotateStatus::KEEP_MOVING) {
      return {status, angle, furthest};
    }
  }
}

bool foundLight(const SimResult& r) {
  return r.status == RotateStatus::OK && std::fabs(r.final_angle) < 5.0f;   // 5 degrees is the project target
}

int main() {
  check(foundLight(simulate(15.0f, 0.023f, 1)), "finds zero from +15 degrees");
  check(foundLight(simulate(-15.0f, 0.023f, 1)), "finds zero from -15 degrees");
  check(foundLight(simulate(60.0f, 0.023f, 1)), "finds zero from past the end of the table");

  // Every start angle from -60 to +60, with the motor wired both ways
  bool all_found = true;
  bool all_found_reversed = true;
  bool limits_kept = true;
  for (int start = -60; start <= 60; start++) {
    SimResult normal = simulate((float)start, 0.023f, 1);
    all_found = all_found && foundLight(normal);
    limits_kept = limits_kept && normal.furthest_steps <= SETTINGS.max_steps_from_start;
    if (std::abs(start) <= 25) {
      SimResult reversed = simulate((float)start, 0.023f, -1);
      all_found_reversed = all_found_reversed && foundLight(reversed);
      limits_kept = limits_kept && reversed.furthest_steps <= SETTINGS.max_steps_from_start;
    }
  }
  check(all_found, "finds zero from every start between -60 and +60");
  check(all_found_reversed, "still finds zero when the motor turns the other way");

  // The real sensors will not match the made-up table exactly
  check(foundLight(simulate(20.0f, 0.015f, 1)), "works when the sensors are weaker than the table");
  check(foundLight(simulate(20.0f, 0.040f, 1)), "works when the sensors are stronger than the table");
  bool all_strengths = true;
  for (int start = -60; start <= 60; start++) {
    for (float slope = 0.012f; slope < 0.10f; slope += 0.002f) {
      all_strengths = all_strengths && foundLight(simulate((float)start, slope, 1));
    }
  }
  check(all_strengths, "finds zero for a wide range of sensor strengths");

  check(simulate(40.0f, 0.023f, 1, 1).status == RotateStatus::BAD_READING, "stops if the light is blocked partway");

  // A ratio that never changes, like a disconnected sensor, must not turn the panel forever
  RotateState stuck;
  RotateStatus status = RotateStatus::KEEP_MOVING;
  int steps = 0;
  while (status == RotateStatus::KEEP_MOVING) {
    status = nextMove(EXAMPLE_CAL_TABLE, EXAMPLE_CAL_TABLE_SIZE, SETTINGS, 0.8f, stuck, steps);
    limits_kept = limits_kept && std::abs(stuck.steps_from_start) <= SETTINGS.max_steps_from_start;
  }
  check(status == RotateStatus::NO_ZERO_FOUND, "gives up if the ratio never changes");
  check(limits_kept, "never turns past the limit");

  std::printf("\n%d failed\n", failures);
  return failures == 0 ? 0 : 1;
}
