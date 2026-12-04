// Turns the panel until both sensors read the same, which means it points at the light (#14)
// In the Serial Monitor, type z to start and s to stop

#include "config.h"
#include "rotate_to_zero.h"

// True if someone typed s. Other keys are ignored, like the newline after z
bool stopRequested() {
  while (Serial.available()) {
    if (Serial.read() == 's') {
      return true;
    }
  }
  return false;
}

void rotateToZero() {
  const RotateSettings settings = {
    (float)ZERO_BAND, (float)DEGREES_PER_STEP, MAX_STEPS_PER_MOVE, MAX_STEPS_FROM_START, MAX_MOVES};
  RotateState state;
  RotateStatus status = RotateStatus::KEEP_MOVING;

  Serial.println("Rotate to zero started. Type s to stop");

  while (status == RotateStatus::KEEP_MOVING) {
    delay(STEADY_TIME_MS);   // let the panel and the readings settle

    if (stopRequested()) {
      Serial.println("Stopped");
      return;
    }

    float ratio = updateRatio();
    int steps = 0;
    // EXAMPLE_CAL_TABLE is made up. Swap in the measured table from the calibration sweep (#10)
    status = nextMove(EXAMPLE_CAL_TABLE, EXAMPLE_CAL_TABLE_SIZE, settings, ratio, state, steps);

    Serial.print("Ratio: "); Serial.print(ratio, 4);
    Serial.print("  Move: "); Serial.print(steps * DEGREES_PER_STEP, 1); Serial.println(" degrees");
    stepMotor(steps);
  }

  switch (status) {
    case RotateStatus::OK:            Serial.print("OK: pointing at the light"); break;
    case RotateStatus::BAD_READING:   Serial.print(state_of_sensors); break;
    case RotateStatus::BAD_TABLE:     Serial.print("BAD_TABLE"); break;
    default:                          Serial.print("NO_ZERO_FOUND"); break;
  }
  Serial.print(". Panel turned "); Serial.print(state.steps_from_start * DEGREES_PER_STEP, 1);
  Serial.println(" degrees from where it started");
}
