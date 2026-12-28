#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkKeyBody.h"
#include "types.h"

struct UnkKey {
    u64 field_0x0;
    UnkKeyBody* field_0x8;
    u32 field_0x10;
    u32 kind;
};
