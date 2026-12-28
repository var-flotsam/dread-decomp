#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1102.h"
#include "game/UnkTgmHolder_b205.h"

struct UnkTgmRef_b205 : base::RefCounted {
    u8 pad_0xc[4];
    UnkTgmHolder_b205* target;
};
