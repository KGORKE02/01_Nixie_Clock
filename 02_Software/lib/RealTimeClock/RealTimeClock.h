#pragma once // tells the compiler to include the header file only once per source file
#include <Arduino.h>
#include "time.h"   // for tm
#include "TimeSource.h"

class RealTimeClock : public TimeSource {
    public:
        bool begin() override;          
        bool isValid() const override;
        bool getTime(tm& out) override;
};