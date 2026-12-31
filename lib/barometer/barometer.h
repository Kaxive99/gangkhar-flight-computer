#pragma once
#include <cmath>

class Barometer {

public:
    explicit Barometer(float groundPressure) : groundPressurePa(groundPressure) {}

    float pressureToAltitudeM(const float pressurePa) {
        const float ratio = pressurePa / groundPressurePa;
        return 44330.0f * (1.0f - std::pow(ratio, 0.1903f));
    }

    float altitudeToPressurePa(const float altitudeM) {
        float pressurePa = groundPressurePa * std::pow((1 - altitudeM / 44330.0f), 5.255f);
        return pressurePa;
    }

private:
    float groundPressurePa;
    float worldBarometerPa;
};


