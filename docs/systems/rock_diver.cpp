// Synthetic inputs for the blend calculations in CRockDiverAIComponent_Aim_l6633b8.cpp
// and CRockDiverAIComponent_Proximity_ovb0105.cpp. No actor, path or animation required.
#include <algorithm>
#include <cmath>
#include <cstdio>

struct Vec {
    float x, y, z;
};

static float dot(Vec a, Vec b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// The direction is supplied at the angle calculation, after the path offset step.
static float aim(Vec forward, Vec side, Vec direction) {
    float cosine = dot(forward, direction) / (std::sqrt(dot(forward, forward)) * std::sqrt(dot(direction, direction)));
    float angle = std::acos(std::clamp(cosine, -1.f, 1.f)) * 57.29578f;
    return ((dot(direction, side) < 0 ? -angle : angle) + 45.f) / 90.f;
}

static float wings(int state, Vec offset, float radius, float cachedSquare, float previous) {
    float d2 = dot(offset, offset);
    if (state != 1 || !(d2 <= radius * radius))
        return previous;
    return std::clamp(d2 / cachedSquare, 0.f, 1.f);
}

int main() {
    const Vec forward{1, 0, 0}, side{0, 1, 0};
    const float square = 150.f * 150.f;
    struct Test {
        const char* name;
        float result, expected;
    };
    const Test tests[] = {
        {"straight", aim(forward, side, forward), 0.5f},
        {"minus 45", aim(forward, side, {1, -1, 0}), 0.f},
        {"plus 45", aim(forward, side, {1, 1, 0}), 1.f},
        {"plus 90", aim(forward, side, side), 1.5f},
        {"outside", wings(1, {151, 0, 0}, 150, square, 0.3f), 0.3f},
        {"boundary", wings(1, {150, 0, 0}, 150, square, 0.3f), 1.f},
        {"half distance", wings(1, {0, 0, 75}, 150, square, 1.f), 0.25f},
        {"endpoint", wings(1, {0, 0, 0}, 150, square, 1.f), 0.f},
        {"outside smaller radius", wings(1, {75, 0, 0}, 60, square, 1.f), 1.f},
        {"inside larger radius", wings(1, {180, 0, 0}, 200, square, 0.f), 1.f},
        {"cached denominator", wings(1, {75, 0, 0}, 100, square, 0.f), 0.25f},
        {"state 2", wings(2, {0, 0, 0}, 150, square, 0.6f), 0.6f},
    };
    int failures = 0;
    for (const auto& test : tests) {
        bool ok = std::fabs(test.result - test.expected) < 0.00001f;
        std::printf("%s %s %.4f\n", ok ? "pass" : "FAIL", test.name, test.result);
        failures += !ok;
    }
    return failures != 0;
}
