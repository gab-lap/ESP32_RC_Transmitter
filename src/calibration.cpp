#include "calibration.h"
#include "config.h"


JoysticksRestingPositions calibrateJoysticks(int LeftJoystickVRxPin, int LeftJoystickVRyPin, int RightJoystickVRxPin, int RightJoystickVRyPin) 
{
    long leftJoystickX = 0, leftJoystickY = 0, rightJoystickX = 0, rightJoystickY = 0;
    const int samples = 100;

    Serial.println("CALIBRATION IN PROGRESS... DON'T MOVE THE ANALOG STICKS");

    for (int i = 0; i < samples; i++) {
        leftJoystickX += analogRead(LeftJoystickVRxPin);
        leftJoystickY += analogRead(LeftJoystickVRyPin);
        rightJoystickX += analogRead(RightJoystickVRxPin);
        rightJoystickY += analogRead(RightJoystickVRyPin);
        delay(10);
        // Since the for loop runs "samples" times, we have 
        // delay(10) * samples = duration of the calibration in ms
    }

    JoysticksRestingPositions restingPositions;
    restingPositions.j1x = leftJoystickX / samples;
    restingPositions.j1y = leftJoystickY / samples;
    restingPositions.j2x = rightJoystickX / samples;
    restingPositions.j2y = rightJoystickY / samples;

    Serial.printf("Calibration OK! Resting Positions: %d, %d, %d, %d\n", 
                  restingPositions.j1x, restingPositions.j1y, restingPositions.j2x, restingPositions.j2y);
    
    return restingPositions;
}


uint8_t processJoystick(int rawValue, int restingPos, int deadzone) {
    // 1. Applichiamo la Deadzone: se siamo vicini al centro, restituiamo il centro esatto
    if (abs(rawValue - restingPos) < deadzone) {
        rawValue = restingPos;
    }

    // 2. Mapping a 0-254 mantenendo il centro a 127
    if (rawValue <= restingPos) {
        // Mappa dalla minima risoluzione al centro (0 -> 127)
        return map(rawValue, MIN_JOYSTICK_RESOLUTION, restingPos, 0, 127);
    } else {
        // Mappa dal centro alla massima risoluzione (127 -> 254)
        return map(rawValue, restingPos, MAX_JOYSTICK_RESOLUTION, 127, 254);
    }
}