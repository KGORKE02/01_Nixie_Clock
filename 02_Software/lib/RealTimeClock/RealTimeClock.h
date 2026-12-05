#pragma once // tells the compiler to include the header file only once per source file
#include <Arduino.h>

class RealTimeClock {
    public:
        void begin();               // Initialize the clock          
        bool isFresh();             // Check if the RTC lost its power after last adjust, use rtc.lostPower()
        void setRTCTime();          // Set the RTC time to System-time, use rtc.adjust()
        void setSystemTime();       // Set the System-time to RTC-Time, use rtc.now()
};