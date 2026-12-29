#include <iostream>
#include <barometer.h>

int main() {
    constexpr float groundPressurePa = 101325.0f;

    std::cout << pressureToAltitudeM(101325.0f, groundPressurePa) << " m \n";
    std::cout << pressureToAltitudeM(100725.0f, groundPressurePa) << " m \n";
    std::cout << pressureToAltitudeM(100125.0f, groundPressurePa) << " m \n";
    return 0;
}