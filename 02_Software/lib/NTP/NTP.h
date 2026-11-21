#pragma once
#include <Arduino.h>
#include "time.h"   // for tm
#include "TimeSource.h"

class NTP : public TimeSource {
    public:
        bool begin() override;          
        bool isValid() const override;
        bool getTime(tm& out) override;
};