#pragma once
#include <Arduino.h>
#include <stdint.h>

class PeriodicTimer {
    public:
        explicit PeriodicTimer(uint32_t periodMs);

        void start();
        void stop();
        bool expired();
    private:
        uint32_t    _periodMs = 0;
        uint32_t    _lastMs = 0;
        bool        _running = false;
};