// Saitama — ClockRange.h
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// The times this firmware accepts when the clock is set by hand (Settings,
// the terminal's `time`, the phone app's set-time command): not before the
// firmware was built, and not more than about ten years after that. A far
// future time typed by mistake would otherwise stick around: the Bitchat
// bridge keeps the latest time it trusted as a floor in NVS. GPS fixes set
// the clock without this check.

#pragma once
#include <cstddef>
#include <cstdint>

namespace ops {
namespace clockrange {

enum class Verdict : uint8_t { Ok, TooEarly, TooLate };

// UTC seconds of the build: BRIDGE_BUILD_EPOCH (the commit time, set by the
// bridge's pre-script) when it is defined, else the compile date less one day
// (__DATE__ is the build machine's local date).
uint32_t earliest();
// About ten years after the build, and never past 2038-01-19: time_t is
// 32 bits on this toolchain.
uint32_t latest();
Verdict  check(uint64_t utc);

// Seconds since 1970 written as plain digits (spaces around are allowed).
// False for anything else, a sign, or a number too large for 64 bits.
bool parseSeconds(const char* text, uint64_t& out);

// UTC seconds of a calendar date and time; false when a field is out of
// range (month 13, 31 February, hour 24...). No time zone is applied.
bool fromCivil(int year, int month, int day, int hour, int minute, int64_t& out);

// "YYYY-MM-DD" of a UTC time.
void formatDate(uint32_t utc, char* out, size_t size);

}  // namespace clockrange
}  // namespace ops
