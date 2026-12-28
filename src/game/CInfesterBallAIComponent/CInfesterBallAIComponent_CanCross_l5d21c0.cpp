// CInfesterBallAIComponent unit (tools/tu_map.py unit 898): fn_71005d21c0, whether the ball may pass from
// segment `from` to segment `to`: yes when they join, otherwise only when the way it rolls (flag +0x1470d)
// agrees with `check` and the target is no wall.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"
#include "types.h"

struct UnkInfesterBallAI_l5d21c0 {
    u8 pad_0x0[0x1470d];
    bool backwards;  // 0x1470d
};

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.01f <= b && a + 0.01f >= b;
}

// Whether the segment's normal points along x, to either side; the two sides are tested in the given order.
static inline bool IsWall(const UnkSegment2D* seg, f32 first, f32 second) {
    return IsNear(fn_7100125e78(seg).x, first) || IsNear(fn_7100125e78(seg).x, second);
}

bool fn_71005d21c0(void* self, void* from, void* to, bool check, void* a4, void* a5, void* a6, void* a7,
                   void* handled) {
    *static_cast<bool*>(handled) = true;
    const UnkInfesterBallAI_l5d21c0* ball = static_cast<const UnkInfesterBallAI_l5d21c0*>(self);
    const UnkSegment2D* seg = static_cast<const UnkSegment2D*>(to);
    if (!fn_71001263bc(static_cast<char*>(from), static_cast<char*>(to), 0.001f) &&
        (check ? !ball->backwards || IsWall(seg, -1.0f, 1.0f) : ball->backwards || IsWall(seg, 1.0f, -1.0f)))
        return false;
    return true;
}
