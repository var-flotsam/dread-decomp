#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCutsceneComponent_b49a3 {
    u8 pad_0x0[0x148];
    base::global::CStrId id;  // 0x148
    u8 pad_0x150[0xb0];
    void* player;  // 0x200
    u8 pad_0x208[0x4];
    u8 field_0x20c;
};
