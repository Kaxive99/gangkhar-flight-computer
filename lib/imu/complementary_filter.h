#pragma once
#include <cmath>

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

    constexpr float Pi = 3.14159265358979323846;
    constexpr float radToDeg = 180.0f / Pi;

inline float accelToAngleDeg(float ax, float az) {
    float angleRad = std::atan2(ax, az);
    return angleRad * radToDeg;
}