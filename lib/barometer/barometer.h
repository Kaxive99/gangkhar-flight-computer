#pragma once
#include <cmath>

class Barometer {

public:
    float pressureToAltitudeM(const float pressurePa, const float groundPressurePa) {
        const float ratio = pressurePa / groundPressurePa;
        return 44330.0f * (1.0f - std::pow(ratio, 0.1903f));
    }

    float altitudeToPressurePa(const float altitudeM,const float groundPressurePa) {
        float pressurePa = groundPressurePa * std::pow((1 - altitudeM / 44330.0f), 5.255f);
        return pressurePa;
    }

private:

};


