#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkBombRequest_ovb0078 {
    u8 pad_0x0[0x60];
    void* field_0x60;
    s32 field_0x68;
    base::math::Vector3 origin;  // 0x6c
    base::math::Vector3 dir;     // 0x78
    base::math::Vector3 back;    // 0x84
    u32 field_0x90;
    u32 field_0x94;
    u8 pad_0x98[0x100 - 0x98];
};
