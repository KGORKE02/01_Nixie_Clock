# Timekeeping 

The time is polled in loop(). If the actual time of the ESP32 system clock is different to the actual displayed time on the tubes, the tubes are updated.

```cpp
bool Timekeeper::update() {
    time_t now = time(nullptr);
    if (now == _lastShown) return false;   // still the same
    _lastShown = now;
    // localtime_r(&now, &tm) → own {hour, minute, second} struct
    return true;                           // new second → refresh tubes
}

// loop()
if (timekeeper.update()){
    // Update nixie clocks
}
// ...
```

## ESP32 system clock (Arduiono Lib)
The ESP32 has a software clock. Its a 64-bit us counter from a hardware timer driven by the main crystal. To this hardware timer is an offset added that 'settimeofday()' sets.

*After power-up of after a hard-reset:* The clock starts at 1970.
*After a soft-reset:* The time is restored by the internal RTC timer.
The clock starts after a hard reset at 01.01.1970.

The drift of the clock depends on the crystal tolerance, roughly 1-3 s/day.

So the system clock have to be initialized and corrected by an external time soource.

**Key functions and methods:**
| Function | Purpose | Returns | Hardware accessed |
|---|---|---|---|
| `time(nullptr)` | Seconds since 1970, UTC | `time_t` (integer seconds) | High-resolution hardware timer (SYSTIMER, crystal-driven) plus a software offset. No I2C, no WiFi. |
| `gettimeofday(&tv, nullptr)` | Read the clock with µs resolution | `int` (0 = OK, -1 = error); fills `tv.tv_sec` and `tv.tv_usec` | Same as `time()` |
| `settimeofday(&tv, nullptr)` | Set the clock | `int` (0 = OK, -1 = error) | Software offset in RAM. By default also the chip's internal RTC timer, so the time survives a soft reset or deep sleep. |
| `setenv("TZ", str, 1)` | Store the timezone string (POSIX format, with DST rule) | `int` (0 = OK) | none (RAM, C library state) |
| `tzset()` | Apply the `TZ` string | `void` | none |
| `localtime_r(&t, &tm)` | `time_t` to `tm` (hour, minute, second, ...) using the timezone | `struct tm*` (pointer to `tm`, `nullptr` on error) | none (calculation) |
| `getLocalTime(&tm, ms)` | Arduino helper: `time()` + `localtime_r()`, true if the year is above 2016. Default timeout 5000 ms, **blocks** with `delay(10)` polling. | `bool` | Same as `time()` |
| `millis()` | Milliseconds since boot (for ages and timeouts) | `unsigned long` | High-resolution hardware timer (`esp_timer`) |

## SNTP
The *Simple Network Time Protocol* fetches the time from the internet.
It needs a WiFi connection, an IP and DNS.

It sends a UDP packet (port 123), then calls `sntp_sync_time()`. By default that calls `settimeofday()` immediately, and then the notification callback runs. The default interval is 1 h.

**Key functions and methods:**
| Function | Purpose | Returns | Hardware accessed |
|---|---|---|---|
| `configTzTime(tz, server1, ...)` | Set the timezone (POSIX string) and start the SNTP client | `void` | The call itself: RAM only. Each later sync uses the **WiFi radio** (DNS lookup + UDP port 123). |
| `configTime(gmtOffset_sec, dstOffset_sec, server1, ...)` | Same, but with fixed offsets and no DST rule | `void` | Same as `configTzTime` |
| `sntp_set_time_sync_notification_cb(cb)` | Register `void cb(struct timeval*)`, called after every successful sync (in the lwIP task, keep it short) | `void` | none (RAM) |
| `sntp_get_sync_status()` | Sync state: `SNTP_SYNC_STATUS_RESET`, `_IN_PROGRESS` or `_COMPLETED`. In immediate mode `COMPLETED` is reported once, then resets (check your core version). | `sntp_sync_status_t` (enum) | none (RAM) |
| `sntp_set_sync_interval(ms)` | Time between syncs (default 3600000 ms, minimum 15 s) | `void` | none (RAM) |
| `sntp_set_sync_mode(mode)` | `SNTP_SYNC_MODE_IMMED` (jump, default) or `SNTP_SYNC_MODE_SMOOTH` (slew with `adjtime`) | `void` | none (RAM) |
| `sntp_sync_time(&tv)` | Applies the received time. The default calls `settimeofday()`. It is weak-linked, so you can override it. | `void` | Same as `settimeofday()` |

For detail information check `esp_ntp.h`.

## RTC DS3231 (RTCLib)

**Key functions and methods:**
| Function | Purpose | Returns | Hardware accessed |
|---|---|---|---|
| `Wire.begin(sda, scl)` | Start the I2C master | `bool` (true = OK) | ESP32-S3 I2C controller, SDA/SCL GPIOs |
| `rtc.begin()` | Probe whether the DS3231 answers. | `bool` (false = chip not found, I2C or wiring fault) | I2C bus, DS3231 (address byte only) |
| `rtc.now()` | Read the current time. Whole seconds, no timezone. | `DateTime` | I2C bus, DS3231 time registers 0x00–0x06 (one 7-byte burst read) |
| `rtc.adjust(DateTime)` | Set the time, restart the chip's sub-second divider, clear OSF | `void` | I2C bus, DS3231 time registers 0x00–0x06 (write), status register 0x0F (read-modify-write) |
| `rtc.lostPower()` | True if the oscillator stopped since the last `adjust()`, so the time is **invalid** | `bool` | I2C bus, DS3231 status register 0x0F, bit 7 (OSF) |
| `rtc.getTemperature()` | Chip temperature (optional) | `float` (°C, 0.25 °C steps) | I2C bus, DS3231 temperature registers 0x11–0x12 |
| `rtc.writeSqwPinMode(mode)` | Configure the SQW pin, e.g. 1 Hz output for a second-edge interrupt (optional) | `void` | I2C bus, DS3231 control register 0x0E, SQW/INT pin (open-drain, needs a pull-up) |
| `DateTime::unixtime()` | Convert to seconds since 1970 (UTC by convention) | `uint32_t` | none (calculation) |
| `DateTime(uint32_t)` | Build a `DateTime` from Unix seconds | `DateTime` (constructor) | none |
| `DateTime::year()` / `month()` / `day()` / `hour()` / `minute()` / `second()` | Individual fields | `uint16_t` (year), `uint8_t` (others) | none |
| `DateTime::isValid()` | Check that the fields form a valid date | `bool` | none |