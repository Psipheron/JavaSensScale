#pragma once

#include <algorithm>

namespace java_sens {

// Converts Java UI sensitivity percentage (0.0 to 200.0, where 100.0 == 0.5)
// into degrees turned per raw mouse count using Java's cubic formula:
// 1.2 * (0.6 * s + 0.2)^3
constexpr double degreesPerCountFromPercent(double percent) {
    const double clamped = std::clamp(percent, 0.0, 200.0);
    const double s = clamped / 200.0;
    const double f = 0.6 * s + 0.2;
    return 1.2 * f * f * f;
}

constexpr double countsFor360FromPercent(double percent) {
    const double degPerCount = degreesPerCountFromPercent(percent);
    return degPerCount > 0.0 ? (360.0 / degPerCount) : 0.0;
}

} // namespace java_sens
