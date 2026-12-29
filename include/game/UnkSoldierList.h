#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An entry of the game manager's list of robot soldiers.
struct UnkSoldierEntry {
    u8 pad_0x0[0x10];
    void* ai;  // 0x10, the robot soldier's AI component
};
static_assert(__builtin_offsetof(UnkSoldierEntry, ai) == 0x10, "UnkSoldierEntry layout");

struct UnkSoldierList {
    UnkSoldierEntry** data;
    u32 count;

    UnkSoldierEntry** begin() { return data; }
    UnkSoldierEntry** end() { return data + count; }
};
