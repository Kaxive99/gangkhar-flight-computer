#include <cmath>
#include <iostream>
#include <cstdlib>
#include "complementary_filter.h"
#include "../lib/control/proportional_controller.h"


constexpr float dt = 0.01f;

int main() {

    ComplementaryFilter filter(0.98f);
    float gyroOnly =  0.0f;

    ProportionalController controller(2.0f);
    std::cout << controller.update(20.0f, 15.0f) <<"\n";

    for (int i = 0; i <= 1000; ++i) {
        float t = i * dt;
        float trueAngle = 30.0f * std::sin(t);
        int noise = std::rand() % 7 - 3;
        float gyroRate = 30.0f * std::cos(t) + 2.0f;
        float accelAngle = trueAngle + noise;
        gyroOnly += gyroRate * dt;
        if (i == 0) {
            filter.reset(accelAngle);
        }

        float filtered = filter.update(gyroRate, accelAngle, dt);

        if (i % 50 == 0) {

            std::cout << t << " | " << trueAngle << " | "  << gyroOnly << " | " << filtered << "\n";
        }
    }
    return 0;
}