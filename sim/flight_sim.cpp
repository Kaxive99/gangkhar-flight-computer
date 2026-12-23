#include <iostream>

#include "flight/flight_state_machine.h"
#include <cstdlib>

#include "../lib/filters/smoother.h"

constexpr float dtSec = 0.01f;
constexpr float motorBurnTimeSec = 2.0f;
constexpr float motorAccelMps2 = 30.2f;
constexpr float gravityMps2 = 9.81f;
constexpr float parachuteSpeedMps2 = -5.0f;
constexpr float maxFlightTimeSec = 70.0f;

constexpr int maxSteps = static_cast<int>(maxFlightTimeSec / dtSec);

FlightStateMachine FlightP;
Smoother speedSmoother(0.9f);

int main() {

    float altitude = 0.0f;
    float velocity = 0.0f;
    float minNoiseM = -0.5;
    float maxNoiseM = 0.5f;
    float prevMeasuredAltitude = 0.0f;
    bool parachuteOpen = false;
    bool hasLaunched = false;

    FlightPhases previousPhase = FlightPhases::Idle;

    for (int i = 0; i < maxSteps; ++i) {
        float t = i * dtSec;
        float acceleration = 0.0f;
        if (t < motorBurnTimeSec) {
            acceleration = motorAccelMps2;
        } else {
            acceleration -= gravityMps2;
        }

        float r = std::rand() / static_cast<float>(RAND_MAX);
        float value = minNoiseM + (maxNoiseM - minNoiseM) * r;
        float noise = -0.5f + 1.0f * r;
        velocity += acceleration * dtSec;
        altitude += velocity * dtSec;
        float measuredAltitude = altitude + noise;
        float measuredSpeed = (measuredAltitude - prevMeasuredAltitude) / dtSec;

        if (i == 0) {
            measuredSpeed = 0.0f;
        }

        prevMeasuredAltitude = measuredAltitude;
        if (altitude > 0) {
            hasLaunched = true;
        }


        if (velocity < 0.0f && !parachuteOpen) {
            parachuteOpen = true;
        }

        if (parachuteOpen) {
            velocity = parachuteSpeedMps2;
        }

        float smoothedSpeed = speedSmoother.update(measuredSpeed);

            FlightPhases phase = FlightP.update(smoothedSpeed, measuredAltitude);

            if (phase != previousPhase) {
                std::cout << t << " | " <<  FlightP.phaseName() << "\n";
                previousPhase = phase;
            }
        if (i % 100 == 0) {
            std::cout << t << " | " << measuredAltitude << " | " << smoothedSpeed << "\n";
            // std::cout << FlightP.phaseName() << "\n";
        }
        if (hasLaunched && altitude <= 0.0f) {
            // std::cout << "Has landed at: " << t <<  "s\n";
            break;
        }

    }

}
