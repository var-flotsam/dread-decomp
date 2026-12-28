// A 2D segment's unit normal: the direction from start to end turned a quarter turn
// counter-clockwise, or zero for a degenerate segment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/UnkSegment2D.h"



UnkVec2Result fn_7100125e78(const UnkSegment2D* seg) {
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 len2 = dx * dx + dy * dy;
    if (len2 > 1.1920929e-7f) {
        f32 inv = 1.0f / sqrtf(len2);
        f32 nx = dx * inv;
        f32 ny = dy * inv;
        return UnkVec2Result(-ny, nx);
    }
    return UnkVec2Result(0.0f, 0.0f);
}
