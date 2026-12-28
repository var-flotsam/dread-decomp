#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// Refers the reference at 0xf0 to `other`'s weak handle.
struct UnkWeakRefF0 {
    u8 unk_0x0[0xf0];
    WeakHandle* field_0xf0;
};
