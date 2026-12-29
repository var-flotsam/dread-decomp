#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitKind_l9ee384.h"
#include "types.h"

struct UnkHitOwner_l9ee384 {
    u8 pad_0x0[0x20];
    UnkHitKind_l9ee384* kind;
};
