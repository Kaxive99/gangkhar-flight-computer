#include <iostream>
#include <barometer.h>

Barometer barometer(101325.0f);

int main() {

    std::cout << barometer.pressureToAltitudeM(101325.0f) << " m \n";
    std::cout << barometer.pressureToAltitudeM(100725.0f) << " m \n";
    std::cout << barometer.pressureToAltitudeM(100125.0f) << " m \n";

    std::cout << barometer.altitudeToPressurePa(0.0f) << " Pa \n";
    std::cout << barometer.altitudeToPressurePa(50.0f) << " Pa \n";
    std::cout << barometer.altitudeToPressurePa(100.0f) << " Pa \n";
    return 0;
}