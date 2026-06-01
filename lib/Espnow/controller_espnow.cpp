#include "controller_espnow.h"
#include <WiFi.h>
#include <esp_now.h>
#include "DataStructs.h"

void ControllerEspnow::findOwnAddress()
{
    uint8_t baseMac[6];

    esp_read_mac(baseMac, ESP_MAC_WIFI_STA);
    Serial.print("Station MAC: ");
    for (int i = 0; i < 5; i++)
    {
        Serial.printf("%02X:", baseMac[i]);
    }
    Serial.printf("%02X\n", baseMac[5]);
}

void ControllerEspnow::initializeWireless()
{

    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK)
    {
        Serial.println("Error initializing ESP-NOW");
        return;
    }
}

void ControllerEspnow::registerPeer(const uint8_t *boatMac)
{
    esp_now_register_send_cb((esp_now_send_cb_t)ControllerEspnow::onDataSent);
    esp_now_register_recv_cb((esp_now_recv_cb_t)ControllerEspnow::onDataReceived);
    esp_now_peer_info_t peerInfo;
    memset(&peerInfo, 0, sizeof(peerInfo));
    memcpy(peerInfo.peer_addr, boatMac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Failed to add peer");
    }
    else
    {
        Serial.print("Registered peer ");
    }
}

void ControllerEspnow::sendData(const uint8_t *boatMac)
{
    esp_err_t result = esp_now_send(boatMac, (uint8_t *)&MotorControl_Struct, sizeof(MotorControl_Struct));

    if (result == ESP_OK)
    {
        Serial.print("Controller says: Sent with success motor control values of: ");
        Serial.print(MotorControl_Struct.leftMotorSignal);
        Serial.print(" and ");
        Serial.println(MotorControl_Struct.rightMotorSignal);
    }
    else
    {
        Serial.print("Controller says: Error sending the data. Error code: ");
        Serial.println(result);
    }
}

void ControllerEspnow::onDataReceived(const uint8_t *mac_addr, const uint8_t *data, int len)
{
    Serial.print("Controller says: Received data from boat ");
    if (len == sizeof(BoatDataStruct))
    {
        memcpy(&BoatData_Struct, data, sizeof(BoatDataStruct));
        Serial.print("Left boat battery state: ");
        Serial.println(BoatData_Struct.batteryStateBatteryLeft);
        Serial.print("Right boat battery state: ");
        Serial.println(BoatData_Struct.batteryStateBatteryRight);
        BoatData_Struct.batteryStateBatteryLeft = BoatData_Struct.batteryStateBatteryLeft;   // Update the global boatdata variable
        BoatData_Struct.batteryStateBatteryRight = BoatData_Struct.batteryStateBatteryRight; // Update the global boatdata variable
        BoatData_Struct.booleanEmergencyStop = BoatData_Struct.booleanEmergencyStop;         // Update the global emergency stop flag
        Serial.print("Controller says: Received emergency stop value: ");
        Serial.println(BoatData_Struct.booleanEmergencyStop);
        ControllerData_Struct.boatDataHasArrived = true; // Set the flag to indicate that boat data has arrived
    }
    else
    {
        Serial.println("Received data of unexpected length");
    }
}

void ControllerEspnow::onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    Serial.print("Controller says: data sent to: ");

    for (int i = 0; i < 6; i++)
    {
        Serial.printf("%02X", mac_addr[i]);
        if (i < 5)
            Serial.print(":");
    }

    if (status == ESP_NOW_SEND_SUCCESS)
    {
        Serial.println(" -> Controller says: Delivery Success");
    }
    else
    {
        Serial.println(" -> Controller says: Delivery Fail");
    }
}
