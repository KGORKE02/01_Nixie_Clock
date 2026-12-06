#include "WiFiManager.h"

WiFiManager::WiFiManager(char* ssid, char* password) {
    _ssid = ssid;
    _password = password;
}

void WiFiManager::begin() {
    WiFi.mode(WIFI_STA);            // WiFi device, no host
    WiFi.setAutoReconnect(false);   // Handle this by myself
    setState(WiFiState::CONNECTING, millis());
    startConnection();
}

void WiFiManager::run() {
    uint32_t    now         = millis();
    bool        connected   = isConnected();

    switch(_wifiState){
        case WiFiState::CONNECTED:
            if(!connected) 
                setState(WiFiState::WAIT_RETRY, now);
            break;
        case WiFiState::CONNECTING:
            // Begin WiFi connection and wait a short time to check the connection result

            if(connected){
                setState(WiFiState::CONNECTED, now);
            } else if((now - _stateSinceMS) > WiFiParams::checkConnectionMS){
                setState(WiFiState::WAIT_RETRY, now);
            }
            break;
        case WiFiState::WAIT_RETRY:
            if(connected){
                setState(WiFiState::CONNECTED, now);
            } else if((now - _stateSinceMS) > WiFiParams::retryIntervalMS){
                setState(WiFiState::CONNECTING, now);
                // Do this only when entering Connecting state
                startConnection();
            }  
            break;
    }
}

bool WiFiManager::isConnected() const {
    if(WiFi.status() == WL_CONNECTED){
        return true;
    }
    return false;
}

IPAddress WiFiManager::getIP() const {
    return WiFi.localIP();
}

int8_t WiFiManager::getRSSI() const {
    return WiFi.RSSI();
}

WiFiState WiFiManager::getWiFiState() const {
    return _wifiState;
}

void WiFiManager::setState(WiFiState wifiState, uint32_t now) {
    _wifiState      = wifiState;
    _stateSinceMS   = now;
}

void WiFiManager::startConnection() {
    WiFi.disconnect();
    WiFi.begin(_ssid, _password);
}