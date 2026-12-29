#include <iostream>
#include <barometer.h>

Barometer barometer;

int main() {
    constexpr float groundPressurePa = 101325.0f;

    std::cout << barometer.pressureToAltitudeM(101325.0f, groundPressurePa) << " m \n";
    std::cout << barometer.pressureToAltitudeM(100725.0f, groundPressurePa) << " m \n";
    std::cout << barometer.pressureToAltitudeM(100125.0f, groundPressurePa) << " m \n";

    std::cout << barometer.altitudeToPressurePa(0.0f, groundPressurePa) << " Pa \n";
    std::cout << barometer.altitudeToPressurePa(50.0f, groundPressurePa) << " Pa \n";
    std::cout << barometer.altitudeToPressurePa(100.0f, groundPressurePa) << " Pa \n";
    return 0;
}