#pragma once
#include <cmath>

class Barometer {

public:
    float pressureToAltitudeM(const float pressurePa, const float groundPressurePa) {
        const float ratio = pressurePa / groundPressurePa;
        return 44330.0f * (1.0f - std::pow(ratio, 0.1903f));
    }

    float altitudeToPressurePa(const float altitude,const float groundPressurePa) {
        float pressurePa = groundPressurePa * pow((1 - altitude / 44330), 5.255);
        return pressurePa;
    }

private:

};


