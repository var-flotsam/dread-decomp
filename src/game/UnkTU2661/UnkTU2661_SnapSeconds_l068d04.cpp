// Unit 2661 (CCutscene::CTunableCutscene): converts a frame count to seconds, snapping to a whole frame when within 0.01.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "types.h"

struct UnkTunable2661_l068d04 {
    u8 pad_0x0[0xc];
    s32 frames;  // 0xc
};

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.01f <= target && value + 0.01f >= target;
}

static inline f32 RoundToHundredths(f32 value) {
    return roundf(value * 100.0f) / 100.0f;
}

// Rounds a time up to the next whole frame when it is within a hundredth of a frame of it.
static inline f32 SnapToFrame(f32 seconds) {
    const f32 frames = RoundToHundredths(seconds * 30.0f);
    const f32 whole = ceilf(frames);
    return (IsNear(frames, whole) ? whole : frames) * (1.0f / 30.0f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_7101068d04(UnkTunable2661_l068d04* self) {
    return SnapToFrame(static_cast<f32>(self->frames) * (1.0f / 30.0f));
}
