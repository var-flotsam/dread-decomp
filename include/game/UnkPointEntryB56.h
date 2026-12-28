#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTimerB56;

struct UnkPointEntryB56 {
    u8 pad_0x0[0x10];
    UnkTimerB56* timer;  // 0x10
};
