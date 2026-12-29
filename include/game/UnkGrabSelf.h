#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrabOwner.h"
#include "types.h"

struct UnkGrabSelf {
    u8 pad_0x0[0x8];
    UnkGrabOwner* owner;
    u8 pad_0x10[0x12b];
    bool used;  // 0x13b
    u8 pad_0x13c[4];
    f32 field_0x140;
    f32 field_0x144;
};
