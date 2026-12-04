// Saitama — ClockRange.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later

#include "ClockRange.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ops {
namespace clockrange {

static constexpr uint32_t DAY_S       = 86400UL;
// Ten years of 365.25 days.
static constexpr uint32_t TEN_YEARS_S = 3652UL * DAY_S + DAY_S / 2;
static constexpr uint32_t TIME_T_MAX  = 0x7FFFFFFFUL;

// Days since 1970-01-01 of a proleptic Gregorian date (H. Hinnant's algorithm).
static int64_t _daysFromCivil(int64_t y, unsigned m, unsigned d)
{
    y -= m <= 2;
    const int64_t  era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = (unsigned)(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (int64_t)doe - 719468;
}

static void _civilFromDays(int64_t z, int& year, unsigned& month, unsigned& day)
{
    z += 719468;
    const int64_t  era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = (unsigned)(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp  = (5 * doy + 2) / 153;
    day   = doy - (153 * mp + 2) / 5 + 1;
    month = mp < 10 ? mp + 3 : mp - 9;
    year  = (int)(yoe + era * 400 + (month <= 2));
}

static unsigned _daysInMonth(int year, unsigned month)
{
    static const uint8_t days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month != 2) return days[month - 1];
    const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return leap ? 29 : 28;
}

uint32_t earliest()
{
#ifdef BRIDGE_BUILD_EPOCH
    return (uint32_t)(BRIDGE_BUILD_EPOCH);
#else
    // "Mmm dd yyyy"; the day is padded with a space.
    static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
    const char* date = __DATE__;
    unsigned month = 1;
    for (unsigned m = 0; m < 12; m++)
    {
        if (strncmp(date, months + m * 3, 3) == 0) { month = m + 1; break; }
    }
    const unsigned day = (date[4] == ' ' ? 0u : (unsigned)(date[4] - '0') * 10u) + (unsigned)(date[5] - '0');
    const int year = atoi(date + 7);
    return (uint32_t)((_daysFromCivil(year, month, day) - 1) * (int64_t)DAY_S);
#endif
}

uint32_t latest()
{
    const uint64_t last = (uint64_t)earliest() + TEN_YEARS_S;
    return last > TIME_T_MAX ? TIME_T_MAX : (uint32_t)last;
}

Verdict check(uint64_t utc)
{
    if (utc < earliest()) return Verdict::TooEarly;
    if (utc > latest())   return Verdict::TooLate;
    return Verdict::Ok;
}

bool parseSeconds(const char* text, uint64_t& out)
{
    if (!text) return false;
    while (*text == ' ') text++;
    if (*text < '0' || *text > '9') return false;   // no sign, no empty text
    errno = 0;
    char* end = nullptr;
    const unsigned long long value = strtoull(text, &end, 10);
    if (errno == ERANGE) return false;
    while (*end == ' ') end++;
    if (*end != '\0') return false;
    out = (uint64_t)value;
    return true;
}

bool fromCivil(int year, int month, int day, int hour, int minute, int64_t& out)
{
    if (year < 1970 || year > 9999 || month < 1 || month > 12 || day < 1 ||
        hour < 0 || hour > 23 || minute < 0 || minute > 59) return false;
    if ((unsigned)day > _daysInMonth(year, (unsigned)month)) return false;
    out = _daysFromCivil(year, (unsigned)month, (unsigned)day) * (int64_t)DAY_S +
          (int64_t)hour * 3600 + (int64_t)minute * 60;
    return true;
}

void formatDate(uint32_t utc, char* out, size_t size)
{
    if (!out || size == 0) return;
    int year;
    unsigned month, day;
    _civilFromDays((int64_t)(utc / DAY_S), year, month, day);
    snprintf(out, size, "%04d-%02u-%02u", year, month, day);
}

}  // namespace clockrange
}  // namespace ops
