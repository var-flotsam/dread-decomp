#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// CEnemyMovement as fn_71010cc9a4 and fn_71010cc9fc see it (UnkEnemyMovement_9a50 in game/UnkEnemyMovement_9a50.h is
// another view of it).
struct UnkEnemyMovement_71010cc9a4 {
    void** vtable;
    u8 pad_0x8[0x3c8];
    u32 field_0x3d0;  // a mask of vtable slot 0x58's flags of the other object the two are given

    u32 vf_0x3a8() { return reinterpret_cast<u32 (*)(UnkEnemyMovement_71010cc9a4*)>(vtable[0x3a8 / 8])(this); }
};
