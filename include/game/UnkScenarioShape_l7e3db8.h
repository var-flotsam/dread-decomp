#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkScenarioBox_l7e3db8.h"
#include "types.h"

struct UnkScenarioShape_l7e3db8 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkScenarioBox_l7e3db8 box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60
    u8 pad_0x61[0xf7];
    void* owner;  // 0x158

    const UnkScenarioBox_l7e3db8& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkScenarioShape_l7e3db8*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkScenarioShape_l7e3db8, owner) == 0x158, "layout");
