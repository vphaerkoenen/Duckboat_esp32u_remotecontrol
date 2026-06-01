#ifndef JOYSTICK_H
#define JOYSTICK_H
#include "Arduino.h"

class Joystick
{
public:
    Joystick() {};
    void initJoystick();
    void leftJoystickMotorControl();
    void rightJoystickMotorControl();
    bool leftJoystickPress();
    bool rightJoystickPress();
};
#endif