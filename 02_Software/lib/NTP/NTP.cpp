#include "NTP.h"

static std::atomic<bool> s_synced{false}; // Flag, for callback, that NTP was synced. Atomic, because its shared

/*  onSync()
        Tis function is a callback function to be registered at the SNTP task and exchange if a NTP synchonization event occured with the clock software.
*/
static void onSync(struct timeval*) {
    s_synced = true;
}

/*
    begin()
        This method registers a NTP timeser to the system timer to automatically update the system time from NTP
        This method also registers an atomic callback function at the SNTP task of the ESP32

*/
void NTP::begin() {
    sntp_set_time_sync_notification_cb(onSync); // pass the function to SNTP as callback
    configTzTime(ntpServer::timezone,ntpServer::domain); // configure domain and timezone
}

/*
    takeSyncEvent()
        This method shall be called periodically from loop()
        This method updated if a synchronization event occurs and resets the flag if so
*/
bool NTP::takeSyncEvent() {
    if(!s_synced.exchange(false)) return false;
    _lastSyncMs = millis();
    _everSynced = true;
    return true;
}
/*
    isFresh()
        This metod shall be called from timekeeper to check
        This method chceks if the system time is fresh (last synchronization event did not occur too long ago)
*/ 
bool NTP::isFresh() {
    return _everSynced && ( (millis() - _lastSyncMs) >= MAX_AGE_MS );
}