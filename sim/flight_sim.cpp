#include <iostream>
#include <fstream>
#include <cstdlib>
#include "flight/flight_state_machine.h"
#include "../lib/filters/smoother.h"
#include "flight_physics.h"
#include "../lib/barometer/barometer.h"

// Simulation
constexpr float dtSec = 0.01f;
constexpr float maxFlightTimeSec = 70.0f;
constexpr int maxSteps = static_cast<int>(maxFlightTimeSec / dtSec);

// Rocket
constexpr float gravityMps2 = 9.81f;
constexpr float rocketWeightKg = 0.28f;
constexpr float bodySpeedMps = 55.0f; // Terminal speed without parachute

// Motor
constexpr float motorBurnTimeSec = 1.7f;
constexpr float engineThrustN = 9.9f;
constexpr float motorAccelMps2 = engineThrustN / rocketWeightKg - gravityMps2;

// Parachute
constexpr float parachuteSpeedMps = 4.5f; // Descent speed with 60cm canopy
constexpr float parachuteDelaySec = 3.0f;
constexpr float parachuteEjectSec = motorBurnTimeSec + parachuteDelaySec;

// Barometer noise
constexpr float minNoisePa = -6.0f;
constexpr float maxNoisePa = 6.0f;
constexpr float groundPressurePa = 101325.0f;

int main() {
    FlightStateMachine FlightP;
    Smoother speedSmoother(0.9f);
    DragAccel drag_accel;
    Barometer barometer;

    // Values remembered between steps
    float altitudeM = 0.0f;
    float velocity = 0.0f;
    float prevMeasuredAltitude = 0.0f;
    bool parachuteOpen = false;
    bool hasLaunched = false;
    FlightPhases previousPhase = FlightPhases::Idle;

    std::ofstream file("flight.csv");
    file << "time,altitude\n";

    for (int i = 0; i < maxSteps; ++i) {
        float t = i * dtSec;

        // 1. Rocket motion
        float acceleration = -gravityMps2;
        if (t < motorBurnTimeSec) {
            acceleration = motorAccelMps2;
        }
        float terminalSpeed = bodySpeedMps;
        if (parachuteOpen) {
            terminalSpeed = parachuteSpeedMps;
        }
        acceleration += drag_accel.dragAccel(velocity, terminalSpeed, gravityMps2);
        velocity += acceleration * dtSec;
        altitudeM += velocity * dtSec;

        if (altitudeM > 0.0f) {
            hasLaunched = true;
        }
        if (t >= parachuteEjectSec) {
            parachuteOpen = true;
        }

        // 2. Measurement
        float r = std::rand() / static_cast<float>(RAND_MAX);
        float noise = minNoisePa + (maxNoisePa - minNoisePa) * r;
        float baroPa = barometer.altitudeToPressurePa(altitudeM,groundPressurePa);
        baroPa += noise;
        float measuredAltitude = barometer.pressureToAltitudeM(baroPa, groundPressurePa);
        float measuredSpeed = (measuredAltitude - prevMeasuredAltitude) / dtSec;
        if (i == 0) {
            measuredSpeed = 0.0f;
        }
        prevMeasuredAltitude = measuredAltitude;

        // 3. Flight phase
        float smoothedSpeed = speedSmoother.update(measuredSpeed);
        FlightPhases phase = FlightP.update(smoothedSpeed, measuredAltitude);

        // 4. Output
        file << t << "," << altitudeM << "\n";
        if (phase != previousPhase) {
            std::cout << t << " | " << FlightP.phaseName() << "\n";
            previousPhase = phase;
        }
        if (i % 100 == 0) {
            std::cout << t << " | " << measuredAltitude << " | " << smoothedSpeed << "\n";
        }
        if (hasLaunched && altitudeM <= 0.0f) {
            std::cout << "Apogee: " << FlightP.getMaxAltitude() << " m\n";
            break;
        }
    }
    return 0;
}