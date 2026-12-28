#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPathPointE {
    void** vtable;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    u8 pad_0x1c[0x4];

    void Destroy() { reinterpret_cast<void (*)(UnkPathPointE*)>(vtable[1])(this); }
};

struct UnkPathPointVec {
    u8 pad_0x0[0x8];
    UnkPathPointE* data;
    u32 count;
};
