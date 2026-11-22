#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include "WiFiState.h"
#include "WiFiParams.h"

// The Wifi Manager is responsible for connecting to Wifi and for keeping up the WiFi connection
class WiFiManager{
    public:
        WiFiManager(char* ssid, char* password);        // Initializing
        void        begin();
        void        run();       // Update function for Loop
        bool        isConnected() const;  // If Clock is connected to WiFi
        IPAddress   getIP() const;           // IPAddress of Clock
        int8_t      getRSSI() const;         // Recieved WiFi signal strength
        WiFiState   getWiFiState() const;
    private:
        void        setState(WiFiState wifiState, uint32_t now);
        void        startConnection();
        WiFiState   _wifiState = WiFiState::CONNECTING;
        uint32_t    _stateSinceMS    =   0;                  // System timer
        const char* _ssid;
        const char* _password;
};