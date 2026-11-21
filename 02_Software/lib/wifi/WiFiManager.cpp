#include "WiFiManager.h"

void WiFiManager::begin() {
    WiFi.waitForConnectResult();
}

void WiFiManager::update() {
    // TBD
}

bool WiFiManager::isConnected() {
    // TBD
}

IPAddress WiFiManager::ip() {
    // TBD
}

int8_t WiFiManager::rssi() {
    // TBD
}