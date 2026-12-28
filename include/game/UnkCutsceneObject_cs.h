#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTake_cs.h"

struct UnkCutsceneObject_cs {
    u8 pad_0x0[0x178];
    UnkTake_cs* take;
};
