#pragma once
#include <Arduino.h>
#include "time.h"
#include "RealTimeClock.h"
#include "NTP.h"

class TimeKeeper {
    public:
        bool begin();
        bool isValid();
        bool getTime(tm& out);
    private:
        NTP _ntp;
        RealTimeClock _rtc;
};