#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkHandle_l230264;

struct UnkAtkSlotOwner_l230264 {
    u8 pad_0x00[0xe0];
    UnkAtkHandle_l230264* owner;
};
