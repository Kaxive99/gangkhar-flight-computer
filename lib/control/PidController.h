#pragma once
#include <algorithm>
class PidController {

public:
    explicit PidController(float kpValue, float kdValue, float kiValue, float integralLimit) : kp(kpValue), kd(kdValue), ki(kiValue), maxIntegralOutput(integralLimit) {}

    float getIntegral() const { return integral; }

    float update(float setpointDeg, float measuredDeg, float dtSec) {
        float error = setpointDeg - measuredDeg;
        if (startValue == false) {
            prevError = error;
            startValue = true;
        }
        float derivative = (error - prevError) / dtSec;
        prevError = error;
        integral += error * dtSec;
        if (ki > 0) {
        integral = std::clamp(integral, -maxIntegralOutput / ki, maxIntegralOutput / ki);
        }
        float integralTerm = std::clamp(ki * integral, -maxIntegralOutput, +maxIntegralOutput);
        return kp * error + integralTerm + kd * derivative;
    }

private:
    bool startValue = false;
    const float maxIntegralOutput;
    const float kp;
    const float kd;
    const float ki;
    float integral = 0.0f;
    float prevError = 0.0f;

};
