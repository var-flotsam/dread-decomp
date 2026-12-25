#pragma once

// UnkPlayerObject: one definition for the 3 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlayerObject {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 field_0x50;
    f32 field_0x54;
    void vf_0x180(u32 a, u32 b) { reinterpret_cast<void (*)(UnkPlayerObject*, u32, u32)>(vtable[0x30])(this, a, b); }
    void vf_0x168(u32 mode, f32 rate) {
        reinterpret_cast<void (*)(UnkPlayerObject*, u32, f32)>(vtable[0x2d])(this, mode, rate);
    }
};
