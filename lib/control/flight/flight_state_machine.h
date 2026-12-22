#pragma once

enum class FlightPhases {Idle, Climb, Descent, Landed};

class FlightStateMachine {
    public:
         FlightPhases update(float verticalSpeedMps, float altitudeM) {
            switch (phase) {
                case FlightPhases::Idle:
                    if (verticalSpeedMps > 0) {
                        phase = FlightPhases::Climb;
                    }
                    break;
                case FlightPhases::Climb:
                    if (verticalSpeedMps < 0.0f) {
                        phase = FlightPhases::Descent;
                    }
                    break;
                case FlightPhases::Descent: {
                    if (altitudeM < 2.5f) {
                        phase = FlightPhases::Landed;
                    }
                    } break;
                    case FlightPhases::Landed:
                    break;
                }
            return phase;
        }

        char PhasesInterpreter() {
             switch (phase) {
                 case FlightPhases::Idle:
                     std::cout << "Rocket is on idle" << "\n";
                 break;
                 case FlightPhases::Climb:
                     std::cout << "Rocket is Climbing" << "\n";
                 break;
                 case FlightPhases::Descent:
                     std::cout << "Rocket is Descending" << "\n";
                 break;
                 case FlightPhases::Landed:
                     std::cout << "Rocket Landed" << "\n";
                 break;

             }
         }
    private:
    FlightPhases phase = FlightPhases::Idle;
};