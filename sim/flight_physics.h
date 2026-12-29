#pragma once
#include <cstdlib>

class DragAccel {
public:
     float dragAccel(float velocityMps, float terminalSpeedMps, float gravityMps2) {
        float ratio = velocityMps / terminalSpeedMps;
        return -gravityMps2 * ratio * std::abs(ratio);
}
};
