#include <cmath>
#include <iostream>
#include <cstdlib>
#include "complementary_filter.h"
#include "pd_controller.h"
#include "../lib/control/proportional_controller.h"
#include "PidController.h"


constexpr float dt = 0.01f;

int main() {

    PidController Pid(4.0f, 3.0f, 2.0f);
    constexpr float wind = 8.0f;
    float angle = 0.0f;
    float velocity = 0.0f;
    for (int i = 0; i <= 1500; i++) {
        float t = i * dt;
        float control = Pid.update(20.0f, angle, dt);
        angle += velocity * dt;
        velocity += (control - wind) * dt;
        if (i % 50 == 0) {
        std::cout << t << " | " << angle << " | "  << velocity << " | " << Pid.integral << "\n";
        }
    }

    return 0;
}