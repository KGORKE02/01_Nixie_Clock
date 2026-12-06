#pragma once // tells the compiler to include the header file only once per source file
#include <Arduino.h>
#include <RTClib.h>

class RealTimeClock {
    public:
        bool begin();               // Initialize the clock          
        bool isFresh();             // Check if the RTC lost its power after last adjust, use rtc.lostPower()
        void setRTCTime();          // Set the RTC time to System-time, use rtc.adjust()
        bool adjustSystemTime();    // Set the System-time to RTC-Time, use rtc.now()
    private:
        RTC_DS3231 _rtc;
};