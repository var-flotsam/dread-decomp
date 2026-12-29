#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkArenaItemName_ovb0108;

struct UnkArenaItemDef_ovb0108 {
    u8 unk_0x0[0x30];
    UnkArenaItemName_ovb0108* name;  // 0x30
};
