#pragma once

class Smoother {
    public:
        explicit Smoother(float alphaValue) : alpha(alphaValue) {}

        float update(float newValue) {
            if (!initialized) {
                value = newValue;
                initialized = true;
                return value;
            }
            value = alpha * value + (1.0f - alpha) * newValue;
            return value;
        }


    private:
        const float alpha;
        float value = 0.0f;
        bool initialized = false;
};