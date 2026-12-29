#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The other object given to CEnemyMovement's two masked-flag functions, asked through slot 0x58.
struct UnkEnemyMovementOther {
    void** vtable;
    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkEnemyMovementOther*)>(vtable[0x58 / 8])(this); }
};
