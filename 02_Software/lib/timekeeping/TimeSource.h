#pragma once
#include <Arduino.h>
#include "time.h"   // for tm

class TimeSource {
    public:
        virtual ~TimeSource() = default;    // Virtual destructor, standard for interface

        virtual bool begin() = 0;          
        virtual bool isValid() const = 0;
        virtual bool getTime(tm& out) const = 0;
};