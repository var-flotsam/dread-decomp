#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkInsertTarget;

struct UnkInsertOwner {
    u8 unk_0x0[0x8];
    UnkInsertTarget* target;  // the object itself is at 8
    u8 unk_0x10[0x20];
    bool dirty;
};
