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
constexpr float worldGroundPressurePa = 97500.0f;
constexpr float landingGroundM = 0.0f;
constexpr int badReadingStep = 200;
constexpr float badReadingPa = 90000.0f;
constexpr float maxAltitudeJumpM = 5.0f;
constexpr int calibrationSamples = 100;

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

int main() {
    FlightStateMachine FlightP;
    Smoother speedSmoother(0.98f);
    DragAccel drag_accel;
    Barometer worldBarometer(worldGroundPressurePa);

    // Values remembered between steps
    float altitudeM = 0.0f;
    float velocity = 0.0f;
    float prevMeasuredAltitude = 0.0f;
    float prevSmoothedSpeed = 0.0f;
    bool parachuteOpen = false;
    FlightPhases previousPhase = FlightPhases::Idle;

    std::ofstream file("flight.csv");
    file << "time,altitude,measured_altitude,speed\n";

    float pressureSumPa = 0.0f;

    for (int j = 0; j < calibrationSamples; ++j) {
        float r100 = std::rand() / static_cast<float>(RAND_MAX);
        float noise100 = minNoisePa + (maxNoisePa - minNoisePa) * r100;

        float worldPa = worldBarometer.altitudeToPressurePa(0);
        worldPa += noise100;
        pressureSumPa += worldPa;
    }
    float measuredGroundPressurePa = pressureSumPa / calibrationSamples;
    Barometer barometer(measuredGroundPressurePa);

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

        if (velocity < 0 && altitudeM < landingGroundM) {
        altitudeM = landingGroundM;
        velocity = 0;
        }

        if (t >= parachuteEjectSec) {
            parachuteOpen = true;
        }

        // 2. Measurement
        float r = std::rand() / static_cast<float>(RAND_MAX);
        float noise = minNoisePa + (maxNoisePa - minNoisePa) * r;
        float baroPa = worldBarometer.altitudeToPressurePa(altitudeM);
        baroPa += noise;
        if (i == badReadingStep) {
            baroPa = badReadingPa;
        }
        float measuredAltitude = barometer.pressureToAltitudeM(baroPa);
        if (std::abs(measuredAltitude - prevMeasuredAltitude) > maxAltitudeJumpM) {
            float predictedAltitude = prevMeasuredAltitude + prevSmoothedSpeed * dtSec;
            measuredAltitude = predictedAltitude;
            std::cout << t <<" | " << "Predicted: " << predictedAltitude << " | " << prevSmoothedSpeed << "\n";
        }
        float measuredSpeed = (measuredAltitude - prevMeasuredAltitude) / dtSec;
        if (i == 0) {
            measuredSpeed = 0.0f;
        }

        prevMeasuredAltitude = measuredAltitude;

        // 3. Flight phase
        float smoothedSpeed = speedSmoother.update(measuredSpeed);
        FlightPhases phase = FlightP.update(smoothedSpeed, measuredAltitude, dtSec);
        prevSmoothedSpeed = smoothedSpeed;

        // 4. Output
        file << t << "," << altitudeM << "," << measuredAltitude << "," << smoothedSpeed << "\n";
        if (phase != previousPhase) {
            std::cout << t << " | " << FlightP.phaseName() << "\n";
            previousPhase = phase;
        }
        if (phase == FlightPhases::Landed) {
            break;
        }
        if (i % 50 == 0) {
            std::cout << t << " | " << measuredAltitude << " | " << smoothedSpeed << "\n";
        }
    }
    std::cout << "Apogee: " << FlightP.getMaxAltitude() << " m\n";
    std::cout << "Avg ground pressure: " << measuredGroundPressurePa << " Pa\n";
    return 0;
}