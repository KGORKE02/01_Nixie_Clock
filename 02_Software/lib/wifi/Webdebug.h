#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "WiFiManager.h"
#include "TimeKeeper.h"

class WebDebug {
    public:
    private:
        AsyncWebServer _server = server(80);
        const WiFiManager& _wifi;
        Time
};