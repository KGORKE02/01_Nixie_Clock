#include "PeriodicTimer.h"

explicit PeriodicTimer::PeriodicTimer(uint32_t periodMs)
    : _periodMs(periodMs) {}

void PeriodicTimer::start() {
    _running = true;
    _lastMs = millis();
}

void PeriodicTimer::stop() {
    _running = false;
}

bool PeriodicTimer::expired() {
    if(!_running) return false;
    uint32_t now = millis();
    if( (now - _lastMs) >= _periodMs ){
        _lastMs = now;
        return true;
    }
    return false;
}