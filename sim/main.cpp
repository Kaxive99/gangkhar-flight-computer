#include <cmath>
#include <iostream>
#include "complementary_filter.h"


constexpr float dt = 0.01f;

int main() {
    for (int i = 0; i < 1000; ++i) {
        float t = i * dt;
        float trueAngle = 30.0f * std::sin(t);
        if (i % 50 == 0) {
            std::cout << t << " | " << trueAngle << "\n";
        }
    }
    return 0;
}