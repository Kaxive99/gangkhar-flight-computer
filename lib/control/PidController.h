#pragma once
#include <algorithm>
class PidController {

public:
    float integral = 0.0f;
    explicit PidController(float kpValue, float kdValue, float kiValue, float integralLimit) : kp(kpValue), kd(kdValue), ki(kiValue), il(integralLimit) {}

    float update(float setpointDeg, float measuredDeg, float dtSec) {
        error = setpointDeg - measuredDeg;
        if (startValue == false) {
            prevError = error;
            startValue = true;
        }
        derivative = (error - prevError) / dtSec;
        prevError = error;
        integral += error * dtSec;
        integral = std::clamp(integral, -il / ki, il / ki);
        float integralTerm = std::clamp(ki * integral, -il, +il);
        return kp * error + integralTerm + kd * derivative;

    }

private:
    bool startValue = false;
    const float il;
    const float kp;
    const float kd;
    const float ki;
    float error;
    float prevError = 0.0f;
    float derivative;
};