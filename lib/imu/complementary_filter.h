#pragma once

class ComplementaryFilter {
    public:
    explicit ComplementaryFilter(float alphaValue) : alpha(alphaValue) {}

    void reset(float startAngleDeg) { angle = startAngleDeg; }

    float update(float gyroRateDegPerSec, float accelAngleDeg, float dtSec) {
        angle = alpha * (angle + gyroRateDegPerSec * dtSec) + (1.0f - alpha) * accelAngleDeg;
        return angle;
    }

    private:
        const float alpha;
        float angle = 0.0f;
};