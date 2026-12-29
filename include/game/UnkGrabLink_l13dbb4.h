#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrabActor_l13dbb4.h"
#include "types.h"

struct UnkGrabLink_l13dbb4 {
    u8 pad_0x0[0x10];
    UnkGrabActor_l13dbb4* target;  // 0x10
};
