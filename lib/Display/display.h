#ifndef DISPLAY_H
#define DISPLAY_H
#include "Arduino.h"

class Display
{
public:
    Display() {};
    int duckboatX = -64;          // starting value for boat x in animation of beginning
    unsigned long lastUpdate = 0; // value for for animation update
    void init();
    void animate();
    void displayBatteryData(String info, uint8_t batteryLevel);
    void displayControllerToBoatSignal();
};

#endif