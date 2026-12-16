#pragma once

class ProportionalController {
    public:
    explicit ProportionalController(float kpValue) : kp(kpValue) {};

    float update(float setPointDeg, float measuredDeg) const {
        float error = setPointDeg - measuredDeg;
        return kp * error;
    }

    private:
    const float kp;
};