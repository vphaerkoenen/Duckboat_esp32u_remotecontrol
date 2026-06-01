//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////// OPERATION DUCK BOAT - CONTROLLER CODE /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
Author: Velipekka Härkönen 2026
*/

#include <Arduino.h>
#include "display.h"
#include "controller_espnow.h"
#include "measure.h"
#include "joystick.h"
#include "DataStructs.h"
#include "Addresses.h"
// #include "Addresses.example.h"       // use this for setting MAC addresses (remember to change the file name to Addresses.h after editing)
Display display;
ControllerEspnow controllerEspnow;
Measure measure;
Joystick joystick;
BoatDataStruct BoatData_Struct;
ControllerDataStruct ControllerData_Struct;
MotorControlStruct MotorControl_Struct;
unsigned long clockRealTime = 0;
unsigned long clockMeasure = 0;
unsigned long clockPushButton = 0;
unsigned long clockMotorControl = 0;
unsigned long clockBoatData = 0;
byte rightJoystickPushCounter = 0;      // counter to track the number of right joystick presses for cycling through display options
int measureInterval = 2000;             // interval for measuring battery voltage in ms, default is 2 seconds
int pushButtonInterval = 300;           // button debounce time in ms
int motorControlInterval = 50;          // interval for sending motor control data in ms
int boatDataIntervalLimit = 3500;       // if no boat data received within the limit, signal is considered weak and display will show that, default is 3,5 seconds

void setup()
{
  Serial.begin(115200);
  delay(1000);
  display.init();
  controllerEspnow.initializeWireless();
  controllerEspnow.registerPeer(MAC_BOAT);
  joystick.initJoystick();
  // controllerEspnow.findOwnAddress(); //   use this for finding own MAC-address (prints in serial monitor)
}

void loop()
{
  if (display.duckboatX < 127) // power up with animation
  {
    display.animate();
  }

  clockRealTime = millis();
  if (clockRealTime - clockMeasure > measureInterval) // time to measure controller battery voltage
  {
    measure.measureControllerBatteryVoltage();
    measureInterval = 5000;
    clockMeasure = millis(); // update clockMeasure for next measure
  }

  if (joystick.leftJoystickPress() && clockRealTime - clockPushButton > pushButtonInterval) // left joystick press -> display controller battery state
  {
    Serial.println("Left joystick pressed");
    Serial.print("Controller battery state: ");
    Serial.println(ControllerData_Struct.batteryState);
    display.displayBatteryData("Controller battery: ", ControllerData_Struct.batteryState);
    clockPushButton = millis(); // update clockPushButton for debounce
  }

  if (joystick.rightJoystickPress() && clockRealTime - clockPushButton > pushButtonInterval) // right joystick press -> cycle through boat battery states and signal strength display
  {
    Serial.println("Right joystick pressed");
    switch (rightJoystickPushCounter)
    {
    case 0:
      Serial.println("Displaying left boat battery state");
      display.displayBatteryData("Boat battery left: ", BoatData_Struct.batteryStateBatteryLeft);
      rightJoystickPushCounter++;
      break;
    case 1:
      Serial.println("Displaying right boat battery state");
      display.displayBatteryData("Boat battery right: ", BoatData_Struct.batteryStateBatteryRight);
      rightJoystickPushCounter++;
      break;
    case 2:
      Serial.println("Displaying controller to boat signal strength");
      display.displayControllerToBoatSignal();
      rightJoystickPushCounter = 0; // Reset counter after third press
      break;
    }
    clockPushButton = millis(); // update clockPushButton for debounce
  }

  if (clockRealTime - clockMotorControl > motorControlInterval) // time to read joystick positions and send motor control data to boat
  {
    joystick.leftJoystickMotorControl();
    joystick.rightJoystickMotorControl();
    controllerEspnow.sendData(MAC_BOAT);
    clockMotorControl = millis(); // update clockMotorControl for next control data send
  }

  if (clockRealTime - clockBoatData > boatDataIntervalLimit) // if no boat data received within the limit, consider signal weak and update display
  {
    ControllerData_Struct.boatDataHasArrived = false; // set global variable to indicate boat data has not arrived
    clockBoatData = millis(); // update clockBoatData for next check
  }
}
