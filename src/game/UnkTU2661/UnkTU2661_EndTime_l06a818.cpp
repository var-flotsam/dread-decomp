// Unit 2661 (CCutscene::CTunableCutscene): the clip's start frame plus the own offset in seconds,
// snapped to a whole frame when within 0.01.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "types.h"

struct UnkClip2661 {
    u8 pad_0x0[8];
    s32 startFrame;  // 0x8
};

struct UnkTunable2661_l06a818 {
    UnkClip2661* clip;  // 0x0
    u8 pad_0x8[4];
    s32 offset;  // 0xc
};

inline bool IsNearFrame(const f32& a, const f32& b) {
    return a - 0.01f <= b && a + 0.01f >= b;
}

inline f32 SnapSeconds(const f32& seconds) {
    const f32 frames = roundf(seconds * 30.0f * 100.0f) / 100.0f;
    const f32 whole = ceilf(frames);
    return (IsNearFrame(frames, whole) ? whole : frames) * (1.0f / 30.0f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_710106a818(UnkTunable2661_l06a818* self) {
    return SnapSeconds((f32)(self->clip->startFrame + self->offset) * (1.0f / 30.0f));
}
