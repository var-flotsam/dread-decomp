#pragma once

// What the per-frame updates of the environment fade's channels share (unit 2607 of tools/tu_map.py,
// src/game/UnkTU2607/): the step of a channel's progress and the blend of a vector of four.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "types.h"

constexpr u32 kUnkFadeChannelCount = 29;

// A channel's value now, where it starts and where it goes.
struct UnkFadeVectorChannel {
    base::math::UnkVector4D now;
    base::math::UnkVector4D from;
    base::math::UnkVector4D to;
};

// The environment fade (UnkEnvironmentFade) as these updates read it.
struct UnkFadeState {
    UnkFadeVectorChannel channel0;  // 0x0
    u8 pad_0x30[0x2b0];
    UnkFadeVectorChannel channel26;  // 0x2e0
    u8 pad_0x310[0xc];
    bool channel26_changed;  // 0x31c
    u8 pad_0x31d[0x2b];
    f32 progress[kUnkFadeChannelCount];  // 0x348
    f32 duration[kUnkFadeChannelCount];  // 0x3bc
    bool done[kUnkFadeChannelCount];     // 0x430

    // Advances channel `i` by `dt` and gives its progress: 1 once it is done, which is when its duration is
    // (nearly) zero or its progress reaches 0.99.
    f32 Step(u32 i, f32 dt) {
        f32 t;
        bool finished = false;
        if (duration[i] <= 0.001f) {
            progress[i] = t = 1.0f;
            finished = true;
        } else {
            t = dt / duration[i] + progress[i];
            progress[i] = t;
            if (t >= 0.99f) {
                progress[i] = t = 1.0f;
                finished = true;
            }
        }
        done[i] = finished;
        return t;
    }
};
static_assert(__builtin_offsetof(UnkFadeState, channel26) == 0x2e0, "UnkFadeState placeholder layout");
static_assert(__builtin_offsetof(UnkFadeState, progress) == 0x348, "UnkFadeState placeholder layout");
static_assert(__builtin_offsetof(UnkFadeState, done) == 0x430, "UnkFadeState placeholder layout");

// A vector of four faded from `from` to `to`.
inline base::math::UnkVector4D UnkFadeBlend(f32 t, const base::math::UnkVector4D& from,
                                            const base::math::UnkVector4D& to) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    base::math::UnkVector4D a = from * (1.0f - t);
    base::math::UnkVector4D b = to * t;
    return a + b;
}
