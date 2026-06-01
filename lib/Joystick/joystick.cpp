#include <Arduino.h>
#include "joystick.h"
#include "DataStructs.h"
#define leftJoystickPressPin 18
#define leftJoystickXPin 32
#define leftJoystickYPin 33
#define rightJoystickXPin 36
#define rightJoystickYPin 39
#define rightJoystickPressPin 19

void Joystick::initJoystick()
{
    pinMode(leftJoystickPressPin, INPUT_PULLUP);
    pinMode(rightJoystickPressPin, INPUT_PULLUP);
    pinMode(leftJoystickXPin, INPUT);
    pinMode(leftJoystickYPin, INPUT);
    pinMode(rightJoystickXPin, INPUT);
    pinMode(rightJoystickYPin, INPUT);
}

void Joystick::leftJoystickMotorControl()
{
    int rawSignal = map(analogRead(leftJoystickYPin), 4095, 0, 1000, 2000);             // map the raw ADC value to a range of 1000-2000 microseconds for motor control 
    Serial.print("Raw left joystick signal: ");                                         // if motors turn wrong way, change the mapping to map(analogRead(leftJoystickYPin), 0, 4095, 1000, 2000) and same for right joystick
    Serial.println(rawSignal);                                                          // or switch order of 2 wires in esc

    int calibratedSignal = rawSignal - 50;                                              // calibrate your joystick here, goal is end value of 1500 in middle position

    if (calibratedSignal > 1470 && calibratedSignal < 1530)                             // joystick dead zone
    {
        calibratedSignal = 1500;
    }

    MotorControl_Struct.leftMotorSignal = constrain(calibratedSignal, 1000, 2000);      // constrain the signal to be between 1000 and 2000 microseconds for motor control
}

void Joystick::rightJoystickMotorControl()
{
    int rawSignal = map(analogRead(rightJoystickYPin), 4095, 0, 1000, 2000);
    Serial.print("Raw right joystick signal: ");
    Serial.println(rawSignal);
    int calibratedSignal = rawSignal - 50;

    if (calibratedSignal > 1470 && calibratedSignal < 1530)
    {
        calibratedSignal = 1500;
    }

    MotorControl_Struct.rightMotorSignal = constrain(calibratedSignal, 1000, 2000);
}

bool Joystick::leftJoystickPress()
{
    if (digitalRead(leftJoystickPressPin) == LOW)
    {
        return true;
    }
    else
    {
        return false;
    }
};
bool Joystick::rightJoystickPress()
{
    if (digitalRead(rightJoystickPressPin) == LOW)
    {
        return true;
    }
    else
    {
        return false;
    }
};