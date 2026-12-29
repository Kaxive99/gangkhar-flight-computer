#pragma once
#include <cmath>

inline float pressureToAltitudeM(const float pressurePa, const float groundPressurePa) {
    const float ratio = pressurePa / groundPressurePa;
    return 44330.0f * (1.0f - std::pow(ratio, 0.1903f));
}