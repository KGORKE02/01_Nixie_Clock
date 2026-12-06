#include "RealTimeClock.h" // include own .h first

bool RealTimeClock::begin() {
    return _rtc.begin();
}

bool RealTimeClock::isFresh(){
    return _rtc.lostPower();
}

void RealTimeClock::setRTCTime() {
    time_t now = time(nullptr); // Read the system time of the ESP32
    _rtc.adjust(DateTime(static_cast<uint32_t>(now))); // Adjust the RTC-System Time to the RTC
}

bool RealTimeClock::adjustSystemTime() {
    if(!begin()) return false; // Check if the RTC is available first
    DateTime now = _rtc.now();      // Fetch the time from the RTC
    struct timeval tv = {           // Convert readings into a timeval
        .tv_sec = static_cast<time_t>(now.unixtime()),  // full UTC seconds since 1970
        .tv_usec = 0
    };
    return settimeofday(&tv, nullptr) == 0;       // 0 = OK                  // Return, that adjusting the time was successful
}