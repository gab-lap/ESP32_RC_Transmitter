#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <Arduino.h>
#include "config.h"

// Structure to memorize the joystick centers (rest positions)
struct JoysticksRestingPositions {
    int j1x, j1y, j2x, j2y;
};

struct DataPackage {
  uint8_t j1x;
  uint8_t j1y;
  uint8_t j2x;
  uint8_t j2y;
  uint8_t j1b : 1;
  uint8_t j2b : 1;

};

// Reads the joystick positions for 1 second and does an initial average of the resting positions
JoysticksRestingPositions calibrateJoysticks(int leftJoystickX, int leftJoystickY, int rightJoystickX, int rightJoystickY);

uint8_t processJoystick(int rawValue, int restingPos, int deadzone);

#endif