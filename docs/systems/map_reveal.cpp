// Area test in fn_7100e79c64 (src/base/reflection/reflection_IsRevealed_le79c64.cpp).
// Stand-ins for the map's origin, cell kinds and sample values. Finite inputs only.
#include <algorithm>
#include <cmath>
#include <cstdio>

struct Cell { unsigned kind; float value; };
struct Box { float left, bottom, right, top; };
static Cell grid[300][650];

static bool revealed(Box box, float ox, float oy, float threshold, float* largest = nullptr) {
    auto index = [](float offset, int low, int high) {
        return static_cast<int>(std::floor(std::clamp(offset * 0.01f, float(low), float(high))));
    };
    const int x0 = index(box.left - ox + 1, 0, 649);
    const int x1 = index(box.right - ox - 1, x0, 649);
    const int y0 = index(box.bottom - oy + 50, 0, 299);
    const int y1 = index(box.top - oy - 50, y0, 299);
    int seen = 0;
    float peak = 0;
    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            const Cell c = grid[y][x];
            seen += c.kind > 3;
            peak = std::max(peak, c.value);
        }
    }
    if (largest)
        *largest = peak;
    return float(seen) / float((x1 - x0 + 1) * (y1 - y0 + 1)) >= threshold;
}

int main() {
    grid[0][0] = {3, 9};
    grid[0][1] = {4, 2};
    grid[1][0] = {6, -1};
    grid[299][649] = {5, 3};
    const Box pair{20, -10, 220, 90};
    float peak = -1;
    const bool tests[] = {
        revealed(pair, 20, -10, 0.5f, &peak) && peak == 9, // unseen cell contributes to maximum
        !revealed(pair, 20, -10, 0.51f),
        !revealed({0, 0, 100, 100}, 0, 0, 0.01f),
        revealed({99, 0, 100, 100}, 0, 0, 1), // first column wins for a narrow box
        !revealed({98, 0, 100, 100}, 0, 0, 1),
        !revealed({0, 0, 100, 149}, 0, 0, 0.5f),
        revealed({0, 0, 100, 150}, 0, 0, 0.5f),
        revealed({0, 50, 100, 51}, 0, 0, 1, &peak) && peak == 0,
        revealed({66000, 31000, 67000, 32000}, 0, 0, 1),
        !revealed({-300, -200, -100, -50}, 0, 0, 0.01f),
        // Far from zero, sample the first column across two rows, then just the upper cell.
        revealed({5000, -3000, 5100, -2800}, 5000, -3000, 0.5f, &peak) && peak == 9,
        revealed({5000, -2900, 5100, -2800}, 5000, -3000, 1, &peak) && peak == 0,
    };
    unsigned passed = 0;
    for (bool ok : tests) {
        if (!ok) {
            std::fprintf(stderr, "Failed case %u\n", passed + 1);
            return 1;
        }
        ++passed;
    }
    std::printf("%u area tests passed\n", passed);
}
