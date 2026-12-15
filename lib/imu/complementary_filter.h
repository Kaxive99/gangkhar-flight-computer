#pragma once

class ComplementaryFilter {
    public:
    explicit ComplementaryFilter(float alphaValue) : alpha(alphaValue) {}

private:
    const float alpha;
    float angle = 0.0f;
};