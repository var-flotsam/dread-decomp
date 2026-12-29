#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActorDef_b43a3.h"
#include "types.h"

struct UnkActorWithDef_b43a3 {
    u8 pad_0x0[0x28];
    UnkActorDef_b43a3* def;  // 0x28
};
