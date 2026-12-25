// Unit 307: three (min, max) float ranges from +8; each valid range (min <= max) is scaled about its own
// midpoint by a per-axis factor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRange.h"
#include "game/UnkRanges.h"
#include "types.h"

static inline f32 Midpoint(const UnkRange& r) { return (r.min + r.max) * 0.5f; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_7100216698(UnkRanges* self, const f32* scale) {
    for (int i = 0; i < 3; ++i) {
        UnkRange& r = self->ranges[i];
        if (r.min <= r.max) {
            f32 mid = Midpoint(r);
            f32 s = scale[i];
            f32 newMax = mid + s * (r.max - mid);
            f32 newMin = mid + s * (r.min - mid);
            r.max = newMax;
            r.min = newMin;
        }
    }
}
