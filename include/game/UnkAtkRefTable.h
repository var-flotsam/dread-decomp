#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkRef.h"

struct UnkAtkRefTable {
    u32 count;  // 0x0
    UnkAtkRef refs[1];  // 0x4
};
