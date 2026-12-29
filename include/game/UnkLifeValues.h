#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// CLifeComponent's life and its maximum, with the call of its vtable slot 0x168.
struct UnkLifeValues {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 max_life;  // 0x50
    f32 life;      // 0x54

    void vf_0x168(bool notify, f32 value, f32 old) {
        reinterpret_cast<void (*)(UnkLifeValues*, bool, f32, f32)>(vtable[0x168 / 8])(this, notify, value, old);
    }
};
