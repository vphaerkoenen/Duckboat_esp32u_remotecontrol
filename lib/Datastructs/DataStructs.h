#ifndef DATA_STRUCTS_H
#define DATA_STRUCTS_H

#include <Arduino.h>

struct BoatDataStruct
{
  uint8_t batteryStateBatteryLeft = 0;
  uint8_t batteryStateBatteryRight = 0;
  bool booleanEmergencyStop = false;
};

struct ControllerDataStruct
{
  uint8_t batteryState = 0;
  bool boatDataHasArrived = false; // global variable to indicate if boat data has arrived(set in espnow, used in display for signal strength display)
};

struct MotorControlStruct
{
  uint16_t leftMotorSignal;
  uint16_t rightMotorSignal;
};

extern BoatDataStruct BoatData_Struct;
extern ControllerDataStruct ControllerData_Struct;
extern MotorControlStruct MotorControl_Struct;

#endif
