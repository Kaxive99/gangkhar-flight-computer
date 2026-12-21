#include <cmath>
#include <iostream>
#include <cstdlib>
#include "complementary_filter.h"
#include "pd_controller.h"
#include "../lib/control/proportional_controller.h"


constexpr float dt = 0.01f;

int main() {

    // ComplementaryFilter filter(0.98f);
    // float gyroOnly =  0.0f;
    //
    // ProportionalController controller(2.0f);
    // std::cout << controller.update(20.0f, 15.0f) <<"\n";
    //
    // for (int i = 0; i <= 1000; ++i) {
    //     float t = i * dt;
    //     float trueAngle = 30.0f * std::sin(t);
    //     int noise = std::rand() % 7 - 3;
    //     float gyroRate = 30.0f * std::cos(t) + 2.0f;
    //     float accelAngle = trueAngle + noise;
    //     gyroOnly += gyroRate * dt;
    //     if (i == 0) {
    //         filter.reset(accelAngle);
    //     }
    //
    //     float filtered = filter.update(gyroRate, accelAngle, dt);
    //
    //     if (i % 50 == 0) {
    //
    //         std::cout << t << " | " << trueAngle << " | "  << gyroOnly << " | " << filtered << "\n";
    //     }
    // }

    PdController controller(4, 3);
    float angle = 0.0f;
    float velocity = 0.0f;
    for (int i = 0; i <= 1000; i++) {
        float t = i * dt;
        float control = controller.update(20.0f, angle, dt);
        velocity += control * dt;
        angle += velocity * dt;
        if (i % 25 == 0) {
        std::cout << t << " | " << angle << " | "  << velocity << "\n";
        }
    }

    return 0;
}