#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiRoot.h"
#include "types.h"

struct UnkTrack;

struct UnkNodeTrack_l2d2cac {
    u8 pad_0x0[0x38];
    u8 weights[0x5c];  // 0x38
    u32 field_0x94;
    u8 pad_0x98[0x10];
    f32 time;  // 0xa8
    u8 pad_0xac[0x4];
    UnkGuiKeyList timer;  // 0xb0

    UnkTrack* AsTrack() { return reinterpret_cast<UnkTrack*>(this); }
};
static_assert(__builtin_offsetof(UnkNodeTrack_l2d2cac, timer) == 0xb0, "UnkNodeTrack_l2d2cac layout");
