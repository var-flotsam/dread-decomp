// Unit 307: three (min, max) float ranges from +8; each valid range (min <= max) has its min and max moved by
// separate per-axis amounts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRange.h"
#include "game/UnkRanges.h"
#include "types.h"

void fn_7100216568(UnkRanges* self, const f32* minDelta, const f32* maxDelta) {
    for (int i = 0; i < 3; ++i) {
        UnkRange& r = self->ranges[i];
        f32 max = r.max;
        f32 min = r.min;
        if (min <= max) {
            f32 dmax = maxDelta[i];
            f32 dmin = minDelta[i];
            f32 newMin = min + dmin;
            f32 newMax = max + dmax;
            r.max = newMax;
            r.min = newMin;
        }
    }
}
