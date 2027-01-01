// c++ -std=c++17 animation_events.cpp -o animation_events && ./animation_events
// One synthetic, sorted event list in frames. Inputs are already snapped.
// Compare fn_71000686e0, fn_7100068950, fn_71000687d8 and the wrap in fn_7100c96870.
// No callbacks, token changes, segment switches or extra exit passes.
#include <algorithm>
#include <array>
#include <iostream>
#include <string>

namespace {
constexpr std::array<int, 4> keys{0, 1, 1, 3};
using Cursor = decltype(keys.begin());

struct Walk {
    Cursor next = keys.begin();

    std::string visit(Cursor end, bool active = true) {
        std::string calls;
        while (next < end) {
            if (active)
                calls += "ABCD"[next - keys.begin()];
            ++next;
        }
        return calls;
    }

    std::string advance(int from, int to, bool wrap = false, bool active = true) {
        std::string calls;
        if (wrap) {
            calls = visit(keys.end(), active);
            next = keys.begin();
            from = 0;
        }
        if (to != from)
            calls += visit(std::upper_bound(keys.begin(), keys.end(), to), active);
        return calls;
    }

    std::string seek(int key, bool from_cursor, bool through_key) {
        const auto lower = std::lower_bound(keys.begin(), keys.end(), key);
        if (!from_cursor)
            next = lower;
        if (!from_cursor && !through_key)
            return {};
        const auto end = through_key ? std::upper_bound(keys.begin(), keys.end(), key) : lower;
        return visit(next > end ? keys.end() : end);
    }
};

bool covers(int start, int end, int frame, int count) {
    // Covers in time_Timeline_ovb0044.cpp (fn_710006bacc), assuming matching class.
    return start <= frame && (frame < end || (frame == end && end == count));
}
}  // namespace

int main() {
    int errors = 0;
    auto check = [&](const char* step, const std::string& got, const std::string& expected) {
        std::cout << step << "  " << (got.empty() ? "-" : got) << '\n';
        if (got != expected)
            ++errors;
    };
    Walk w;
    check("fresh 0 -> 0", w.advance(0, 0), "");
    check("0 -> 1", w.advance(0, 1), "ABC");
    check("1 -> 0", w.advance(1, 0), "");
    check("0 -> 1 again", w.advance(0, 1), "");
    check("1 -> 3 wrap", w.advance(1, 0, true), "D");
    check("0 -> 1 after wrap", w.advance(0, 1), "ABC");
    check("1 -> 1 through wrap", w.advance(1, 1, true), "DABC");
    check("seek 1, exact", w.seek(1, false, true), "BC");
    check("seek 0, past limit", w.seek(0, true, true), "D");
    check("seek 0, reposition", w.seek(0, false, false), "");
    check("seek before 1", w.seek(1, true, false), "A");
    check("seek through 1", w.seek(1, true, true), "BC");
    // Model the two gates separately (02df844, 02dfb6c, 02d2aa0). Assume the animated
    // step, nonnegative global weights, no activation reset and no wrap here.
    Walk node;
    int frame = 0;
    auto step = [&](int frames, float weight, float threshold = 0, bool launch = true) {
        if (weight == 0)
            return std::string{};
        int from = frame;
        frame += frames;
        return node.advance(from, frame, false, launch && weight >= threshold);
    };
    check("zero weight", step(1, 0), "");
    check("positive weight 0 -> 1", step(1, 0.25f), "ABC");
    check("drop to zero", step(2, 0), "");
    check("at threshold 1 -> 3", step(2, 0.5f, 0.5f), "D");
    if (frame != 3)
        ++errors;
    node = Walk{};
    frame = 0;
    check("below threshold 0 -> 1", step(1, 0.25f, 0.5f), "");
    check("dispatch on 1 -> 3", step(2, 1), "D");
    node = Walk{};
    frame = 0;
    check("launch off 0 -> 1", step(1, 1, 0, false), "");
    check("launch on 1 -> 3", step(2, 1), "D");
    if (!covers(1, 2, 1, 3) || covers(1, 2, 2, 3) || !covers(3, 3, 3, 3))
        ++errors;
    return errors ? 1 : 0;
}
