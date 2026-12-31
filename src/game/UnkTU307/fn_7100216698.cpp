// Unit 307: three (min, max) float ranges from +8; each valid range (min <= max) is scaled about its own
// midpoint by a per-axis factor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRange.h"
#include "game/UnkRanges.h"
#include "types.h"

static inline f32 Midpoint(const UnkRange& r) { return (r.min + r.max) * 0.5f; }

static inline void ScaleValid(UnkRange& r, f32 scale, f32 centre) {
    if (r.min <= r.max) {
        const f32 newMax = centre + scale * (r.max - centre);
        const f32 newMin = centre + scale * (r.min - centre);
        r.max = newMax;
        r.min = newMin;
    }
}

void fn_7100216698(UnkRanges* self, const f32* scale) {
    for (int i = 0; i < 3; ++i) {
        ScaleValid(self->ranges[i], scale[i], Midpoint(self->ranges[i]));
    }
}
