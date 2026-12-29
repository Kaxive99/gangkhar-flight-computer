#pragma once
#include <cmath>

enum class FlightPhases {Idle, Climb, Descent, Landed};


constexpr float launchSpeedMps = 5.0f;
constexpr float launchAltitudeM = 2.0f;
constexpr float apogeeDropM = 3.0f;
constexpr float landedMaxSpeedMps = 1.5f;
constexpr float landedTimeInSec = 3.0f;


class FlightStateMachine {
    public:
         FlightPhases update(float verticalSpeedMps, float altitudeM, float dtSec) {
             if (altitudeM > maxAltitude) {
                 maxAltitude = altitudeM;
             }
             switch (phase) {
                 case FlightPhases::Idle:
                     if (verticalSpeedMps > launchSpeedMps && altitudeM > launchAltitudeM) {
                         phase = FlightPhases::Climb;
                     }
                     break;
                 case FlightPhases::Climb:
                     if (verticalSpeedMps < 0.0f && altitudeM < maxAltitude - apogeeDropM) {
                         phase = FlightPhases::Descent;
                     }
                     break;
                 case FlightPhases::Descent:
                     if (std::abs(verticalSpeedMps) < landedMaxSpeedMps) {
                         stillTimeSec += dtSec;
                         if (landedTimeInSec < stillTimeSec) {
                         phase = FlightPhases::Landed;
                         }
                     } else {
                         stillTimeSec = 0;
                     }
                     break;
                 case FlightPhases::Landed:
                     break;
             }
             return phase;
        }

        const char* phaseName() const {
                 switch (phase) {
                     case FlightPhases::Idle:    return "Idle";
                     case FlightPhases::Climb:   return "Climb";
                     case FlightPhases::Descent: return "Descent";
                     case FlightPhases::Landed:  return "Landed";
                 }
                 return "Unknown";
             }

        float getMaxAltitude() const {return maxAltitude;}

    private:
        FlightPhases phase = FlightPhases::Idle;
        float maxAltitude = 0.0f;
        float stillTimeSec = 0.0f;
};