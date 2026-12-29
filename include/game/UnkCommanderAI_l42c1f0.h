#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::reflection {
class CType;
}

// The commander's AI component: the arena's left edge, its floor and its right edge.
struct UnkCommanderAI_l42c1f0 {
    void** vtable;
    u8 pad_0x8[0x15d1c - 0x8];
    f32 area[3];  // 0x15d1c
    u8 pad_0x15d28[0x15ed0 - 0x15d28];
    bool field_0x15ed0;
    bool field_0x15ed1;
    bool field_0x15ed2;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkCommanderAI_l42c1f0*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkCommanderAI_l42c1f0, field_0x15ed0) == 0x15ed0, "layout");
