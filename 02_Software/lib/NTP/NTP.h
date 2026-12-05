#pragma once
#include <Arduino.h>
#include <atomic>
#include "ntpServer.h"
#include <esp_sntp.h>

class NTP {
    public:
        void begin();          
        bool takeSyncEvent();
        bool isFresh();
    private:
        uint32_t _lastSyncMs = 0;
        bool _everSynced = false;
        static constexpr uint32_t MAX_AGE_MS = ( 2.5 * 60 * 60 * 1000); // 2.5 h
};