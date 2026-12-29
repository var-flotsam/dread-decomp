#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGrabLife_l4411 {
    void** vtable;
    u8 pad_0x8[0x4c];
    f32 life;  // 0x54
    u8 pad_0x58[0x4];
    bool guarded;  // 0x5c

    void vf_0x168(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkGrabLife_l4411*, f32, bool)>(vtable[0x168 / 8])(this, value, flag);
    }
};
