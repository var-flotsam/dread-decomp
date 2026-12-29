#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CArenaManager/UnkArenaItemDef_ovb0108.h"
#include "types.h"

struct UnkArenaRefObj_ovb0108 {
    virtual void vf_0x0();
    virtual ~UnkArenaRefObj_ovb0108();
    s32 ref_count;
    UnkArenaItemDef_ovb0108* def;  // 0x10
};
