#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIHolder.h"
#include "types.h"

struct UnkGrabOwner {
    u8 pad_0x0[0x240];
    UnkAIHolder* holder;
};
