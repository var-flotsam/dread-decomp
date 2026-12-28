#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkTarget.h"
#include "types.h"

struct UnkTracker {
    u8 pad_0x0[0x30];
    UnkTarget* field_0x30;
};
