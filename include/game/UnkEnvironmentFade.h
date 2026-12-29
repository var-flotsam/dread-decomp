#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "types.h"

// A float faded from `from` to `to`.
struct UnkFadePair {
    f32 from;
    f32 to;
};

constexpr u32 kFadeChannels = 29;

struct UnkEnvironmentFade {
    base::math::UnkVector4D field_0x0;   // channel 0: where it starts
    base::math::UnkVector4D field_0x10;  // channel 0: the value now
    base::math::UnkVector4D field_0x20;  // channel 0: where it goes
    f32 field_0x30;              // channel 1: where it starts
    f32 field_0x34;              // channel 1: the value now
    f32 field_0x38;              // channel 1: where it goes
    f32 field_0x3c[2];           // channel 2: where it starts
    f32 field_0x44[2];           // channel 2: the value now
    f32 field_0x4c[2];           // channel 2: where it goes
    u8 pad_0x54[0x30];
    base::math::UnkVector4D field_0x84;  // channel 4: where it starts
    base::math::UnkVector4D field_0x94;  // channel 4: where it goes
    UnkFadePair field_0xa4[8];  // channel 5: two sets of four floats, interleaved
    base::math::UnkVector4D field_0xe4;  // channel 6: where it starts
    base::math::UnkVector4D field_0xf4;  // channel 6: where it goes
    UnkFadePair field_0x104;  // channel 7
    u8 pad_0x10c[0x70];
    base::math::CVector3D field_0x17c;  // channel 10: where it starts
    base::math::CVector3D field_0x188;  // channel 10: where it goes
    base::math::CVector3D field_0x194;  // channel 11: where it starts
    base::math::CVector3D field_0x1a0;  // channel 11: where it goes
    u8 pad_0x1ac[0xc5];
    u8 field_0x271;  // passed with the texture
    u8 pad_0x272[0x6];
    base::global::CFilePathStrId field_0x278;  // the texture's path
    UnkResRef field_0x280;       // the texture
    u8 pad_0x288[0x58];
    base::math::UnkVector4D field_0x2e0;  // channel 26: the value now
    base::math::UnkVector4D field_0x2f0;  // channel 26: where it starts
    base::math::UnkVector4D field_0x300;  // channel 26: where it goes
    u8 pad_0x310[0xc];
    u8 field_0x31c;  // set when channel 26 starts
    u8 pad_0x31d[0x2b];
    f32 progress[kFadeChannels];
    f32 duration[kFadeChannels];
    bool done[kFadeChannels];

    // Starts channel `i`: it is done at once when the duration is (nearly) zero.
    void Start(u32 i, f32 time) {
        duration[i] = time;
        done[i] = false;
        bool lo_ok = time - 0.001f <= 0.0f;
        bool hi_ok = time + 0.001f >= 0.0f;
        progress[i] = hi_ok && lo_ok ? 1.0f : 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkEnvironmentFade, field_0x104) == 0x104, "UnkEnvironmentFade placeholder layout");
static_assert(__builtin_offsetof(UnkEnvironmentFade, progress) == 0x348, "UnkEnvironmentFade placeholder layout");
static_assert(__builtin_offsetof(UnkEnvironmentFade, duration) == 0x3bc, "UnkEnvironmentFade placeholder layout");
static_assert(__builtin_offsetof(UnkEnvironmentFade, done) == 0x430, "UnkEnvironmentFade placeholder layout");
static_assert(__builtin_offsetof(UnkEnvironmentFade, field_0x17c) == 0x17c, "UnkEnvironmentFade placeholder layout");
static_assert(__builtin_offsetof(UnkEnvironmentFade, field_0x31c) == 0x31c, "UnkEnvironmentFade placeholder layout");

struct UnkEnvironmentManager {
    u8 pad_0x0[0x28];
    UnkEnvironmentFade fade;  // 0x28
    u8 pad_0x478[0x4c8 - 0x478];
};
static_assert(sizeof(UnkEnvironmentManager) == 0x4c8, "layout");
