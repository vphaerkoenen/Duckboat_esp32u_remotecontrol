#include <Arduino.h>
#include "measure.h"
#include "DataStructs.h"

#define measureVoltagePin 34

void Measure::measureControllerBatteryVoltage()
{
    int adcValue;
    adcValue = analogRead(measureVoltagePin);
    if (adcValue <= batteryIsEmptyAdcvalue)
    {
        adcValue = batteryIsEmptyAdcvalue;
    }
    else if (adcValue >= batteryIsChargedAdcvalue)
    {
        adcValue = batteryIsChargedAdcvalue;
    }
    uint8_t voltagePercent = map(adcValue, batteryIsEmptyAdcvalue, batteryIsChargedAdcvalue, 0, 100);
    Serial.print("Controller battery state measured: ");
    Serial.print(voltagePercent);
    Serial.println(" %");
    ControllerData_Struct.batteryState = voltagePercent;
}