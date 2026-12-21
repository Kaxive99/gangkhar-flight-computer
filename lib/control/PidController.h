#pragma once

class PidController {

public:
    float integral = 0.0f;
    explicit PidController(float kpValue, float kdValue, float kiValue) : kp(kpValue), kd(kdValue), ki(kiValue) {}

    float update(float setpointDeg, float measuredDeg, float dtSec) {
        error = setpointDeg - measuredDeg;
        if (startValue == false) {
            prevError = error;
            startValue = true;
        }
        derivative = (error - prevError) / dtSec;
        prevError = error;
        integral += error * dtSec;
        return kp * error + ki * integral + kd * derivative;

    }

private:
    bool startValue = false;
    const float kp;
    const float kd;
    const float ki;
    float error;
    float prevError = 0.0f;
    float derivative;
};