#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An element (0x90 bytes) of the array at +0x30 of the object fn_710119aee8 constructs, which has 60.
struct UnkElement_710119aee8 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    f32 field_0xc[32];
    u32 field_0x8c;

    UnkElement_710119aee8() : field_0x0(0), field_0x4(0), field_0x8(0), field_0x8c(0xfe) {
        for (f32& value : field_0xc)
            value = 0.0f;
    }
};
static_assert(sizeof(UnkElement_710119aee8) == 0x90, "UnkElement_710119aee8 layout");
