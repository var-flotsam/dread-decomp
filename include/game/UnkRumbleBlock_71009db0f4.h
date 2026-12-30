#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/UnkRumblePathId.h"
#include "game/UnkRumbleOffset.h"
#include "types.h"

struct UnkRumbleBlock_71009db0f4 {
    u32 field_0x0;
    u8 pad_0x4[0x1c];
    UnkRumblePathId field_0x20;
    UnkRumbleOffset field_0x28;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    u8 pad_0x54[8];
    f32 field_0x5c;
    u8 pad_0x60[0xc];
    bool field_0x6c;
    bool field_0x6d;
};
