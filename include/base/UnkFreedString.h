#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct alignas(16) UnkFreedString {
    u64 unk_0x0[6];

    ~UnkFreedString();
};
