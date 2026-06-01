#ifndef CONTROLLER_ESPNOW_H
#define CONTROLLER_ESPNOW_H
#include "Arduino.h"
#include <WiFi.h>
#include <esp_now.h>

class ControllerEspnow
{
public:
    ControllerEspnow() {};
    void findOwnAddress();
    void initializeWireless();
    void registerPeer(const uint8_t *boatMac);
    void sendData(const uint8_t *boatMac);
    static void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
    static void onDataReceived(const uint8_t *mac_addr, const uint8_t *data, int len);
};
#endif