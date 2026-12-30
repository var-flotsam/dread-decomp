#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The block fn_710014d150 takes. Another view of UnkViewport_b0154r (game/UnkViewport_b0154r.h), its x and y as one
// value.
struct UnkBlock_710014d150 {
    u64 field_0x0;
    u32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    UnkBlock_710014d150() : field_0x0(0), field_0x8(0), field_0xc(0), field_0x10(0.0f), field_0x14(1.0f) {}
};
