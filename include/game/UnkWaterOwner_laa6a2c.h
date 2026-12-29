#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCollisionRecord.h"
#include "game/UnkWaterSub_b57.h"
#include "types.h"

struct UnkWaterOwner_laa6a2c {
    u8 pad_0x0[0x220];
    UnkWaterSub_b57* field_0x220;
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkWaterOwner_laa6a2c, collision) == 0x2a0, "layout");
