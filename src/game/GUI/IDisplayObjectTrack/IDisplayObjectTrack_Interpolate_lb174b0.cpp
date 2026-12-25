// GUI::IDisplayObjectTrack unit: a keyframe track's value between key i and i + 1 (step, linear or cubic).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// As the caller (IDisplayObjectTrack_Sample_lb17198.cpp) declares it.
struct UnkTrackKeys_lb17198;

struct UnkKey174b0 {
    u32 field_0x0;
    f32 value;  // 0x4
};

struct UnkKeyArray174b0 {
    UnkKey174b0* data;
    u32 count;  // 0x8

    const UnkKey174b0& operator[](u32 index) const { return data[index]; }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_7100b174b0(u32 mode, UnkTrackKeys_lb17198* track_keys, u32 index, bool wrap, f32 t) {
    const UnkKeyArray174b0& keys = *reinterpret_cast<const UnkKeyArray174b0*>(track_keys);
    switch (mode) {
    case 1:
        return keys[index].value * (1.0f - t) + keys[index + 1].value * t;
    case 3: {
        // A Catmull-Rom curve; past either end the track wraps around or goes on straight.
        const f32& p1 = keys[index].value;
        const f32& p2 = keys[index + 1].value;
        const f32 step = p2 - p1;
        f32 p0;
        const s32 previous = static_cast<s32>(index) - 1;
        if (previous >= 0)
            p0 = keys[previous].value;
        else if (wrap)
            p0 = keys[keys.count - 1].value;
        else
            p0 = p1 - step * 2.0f;
        f32 p3;
        const u32 next = index + 2;
        if (next < keys.count)
            p3 = keys[next].value;
        else if (wrap)
            p3 = keys[0].value;
        else
            p3 = p1 + step * 2.0f;

        const f32 t2 = t * t;
        const f32 t3 = t2 * t;
        return 0.5f * (2.0f * p1 + (p2 - p0) * t + (-5.0f * p1 + 2.0f * p0 + 4.0f * p2 - p3) * t2 +
                       (3.0f * p1 - p0 - 3.0f * p2 + p3) * t3);
    }
    default:
        return keys[index].value;
    }
}
