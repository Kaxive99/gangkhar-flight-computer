#include <iostream>

#include "flight/flight_state_machine.h"

constexpr float dtSec = 0.01f;
constexpr float motorBurnTimeSec = 2.0f;
constexpr float motorAccelMps2 = 30.2f;
constexpr float gravityMps2 = 9.81f;
constexpr float parachuteSpeedMps2 = -5.0f;
constexpr float maxFlightTimeSec = 70.0f;

constexpr int maxSteps = static_cast<int>(maxFlightTimeSec / dtSec);

FlightStateMachine FlightP;

int main() {

    float altitude = 0.0f;
    float velocity = 0.0f;
    bool parachuteOpen = false;
    bool hasLaunched = false;

    for (int i = 0; i < maxSteps; ++i) {
        float t = i * dtSec;
        float acceleration = 0.0f;
        if (t < motorBurnTimeSec) {
            acceleration = motorAccelMps2;
        } else {
            acceleration -= gravityMps2;
        }

        velocity += acceleration * dtSec;
        altitude += velocity * dtSec;

        if (altitude > 0) {
            hasLaunched = true;
        }


        if (velocity < 0.0f && !parachuteOpen) {
            parachuteOpen = true;
        }

        if (parachuteOpen) {
            velocity = parachuteSpeedMps2;
        }

        if (i % 100 == 0) {
            std::cout << t << " | " << altitude << " | " << velocity << "\n";
            FlightP.update(velocity, altitude);
            std::cout << FlightP.PhasesInterpreter() << "\n";
        }
        if (hasLaunched && altitude <= 0.0f) {
            // std::cout << "Has landed at: " << t <<  "s\n";
            break;
        }

    }

}
