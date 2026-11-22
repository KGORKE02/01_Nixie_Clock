#include "NTP.h"
#include "ntpServer.h"

bool NTP::begin() {
    configTime(0, 0, ntpServer::domain );  
    setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
    tzset();
}

bool NTP::isValid() const {

}

bool getTime(tm& out) const {
    
}