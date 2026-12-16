#include <iostream>

#include "proportional_controller.h"
#include "complementary_filter.h"

constexpr float dt = 0.01f;

int main() {
    float angle = 0.0f;
    constexpr float target = 20.0f;

    ProportionalController controller(1.5f);

    for (int i = 0; i <= 300; ++i) {
    float t = i * dt;
        float control = controller.update(target, angle);
        angle += control * dt;



        if (i % 50 == 0) {
            std::cout << t << " | " << angle << "\n";
        }
    }
}