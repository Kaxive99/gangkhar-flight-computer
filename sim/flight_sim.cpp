#include <iostream>
#include <fstream>
#include <cstdlib>
#include "flight/flight_state_machine.h"
#include "../lib/filters/smoother.h"
#include <cmath>

constexpr float dtSec = 0.01f;
constexpr float motorBurnTimeSec = 1.7f;
constexpr float gravityMps2 = 9.81f;
constexpr float parachuteSpeedMps = 4.5f; // Descent speed with 60cm canopy
constexpr float maxFlightTimeSec = 70.0f;
constexpr float parachuteDelaySec = 3.0f;
constexpr float bodySpeedMps = 55.0f; // Terminal speed without parachute
constexpr float engineThrustN = 9.9f;
constexpr float rocketWeightKg = 0.28f;
constexpr float motorAccelMps2 = engineThrustN / rocketWeightKg -gravityMps2;

constexpr int maxSteps = static_cast<int>(maxFlightTimeSec / dtSec);

FlightStateMachine FlightP;
Smoother speedSmoother(0.9f);


inline float dragAccel(float velocityMps, float terminalSpeedMps) {
    float ratio = velocityMps / terminalSpeedMps;
    return -gravityMps2 * ratio * std::abs(ratio);
}

int main() {

    float parachuteEjectSec = motorBurnTimeSec + parachuteDelaySec;
    float altitude = 0.0f;
    float velocity = 0.0f;
    float minNoiseM = -0.5;
    float maxNoiseM = 0.5f;
    float prevMeasuredAltitude = 0.0f;
    bool parachuteOpen = false;
    bool hasLaunched = false;

    FlightPhases previousPhase = FlightPhases::Idle;


    std::ofstream file("flight.csv");
    file << "time,altitude\n";

    for (int i = 0; i < maxSteps; ++i) {
        float t = i * dtSec;
        float acceleration = 0.0f;


        if (t < motorBurnTimeSec) {
            acceleration = motorAccelMps2;
        } else {
            acceleration -= gravityMps2;
        }
        float terminalSpeed = bodySpeedMps;
        if (parachuteOpen) {
            terminalSpeed = parachuteSpeedMps;
        }
        acceleration += dragAccel(velocity, terminalSpeed);

        float r = std::rand() / static_cast<float>(RAND_MAX);
        float noise = minNoiseM + (maxNoiseM - minNoiseM) * r;
        velocity += acceleration * dtSec;
        altitude += velocity * dtSec;
        float measuredAltitude = altitude + noise;
        float measuredSpeed = (measuredAltitude - prevMeasuredAltitude) / dtSec;

        file << t << "," << altitude <<"\n";

        if (i == 0) {
            measuredSpeed = 0.0f;
        }
        prevMeasuredAltitude = measuredAltitude;
        if (altitude > 0) {
            hasLaunched = true;
        }
        if (t >= parachuteEjectSec && !parachuteOpen) {
            parachuteOpen = true;
        }

        float smoothedSpeed = speedSmoother.update(measuredSpeed);
        FlightPhases phase = FlightP.update(smoothedSpeed, measuredAltitude);

        if (phase != previousPhase) {
            std::cout << t << " | " <<  FlightP.phaseName() << "\n";
            previousPhase = phase;
        }
        if (i % 100 == 0) {
            std::cout << t << " | " << measuredAltitude << " | " << smoothedSpeed << "\n";
        }
        if (hasLaunched && altitude <= 0.0f) {
            std::cout << "Apogee: " << FlightP.getMaxAltitude() << " m\n";
            break;
        }

    }

}
