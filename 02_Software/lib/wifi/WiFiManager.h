#pragma once
#include <Arduino.h>
#include "WiFi.h"
#include "WiFiState.h"

// The Wifi Manager is responsible for connecting to Wifi and for keeping up the WiFi connection
class WiFiManager{
    public:
        void        begin();        // Initializing
        void        update();       // Update function for Loop
        bool        isConnected();  // If Clock is connected to WiFi
        IPAddress   ip();           // IPAddress of Clock
        int8_t      rssi();         // Recieved WiFi signal strength
    private:
        WiFiState   _wifi_state     =   WiFiState::IDLE;    // Connection state
        uint32_t    _state_Since    =   0;                  // System timer
};