#pragma once

#include <chrono>

namespace utils {

using SteadyClock = std::chrono::steady_clock;
using TimePoint = SteadyClock::time_point;

inline TimePoint nowSteady() { return SteadyClock::now(); }

inline long long msSince(TimePoint start) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(SteadyClock::now() - start).count();
}

} // namespace utils