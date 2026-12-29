#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU341.h"
#include "types.h"

// A camera-rail node (UnkRailNode_b43a3) as its move constructor builds it: the vtable, the three words and the
// callback set moved over.
struct UnkRailNodeRaw {
    void* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 pad_0x14;
    UnkHalf_cu set;  // 0x18
};
static_assert(sizeof(UnkRailNodeRaw) == 0x58, "UnkRailNodeRaw layout");
