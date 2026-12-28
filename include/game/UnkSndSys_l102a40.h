#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSndMap_l102a40.h"
#include "types.h"

struct UnkSndSys_l102a40 {
    u8 pad_0x0[0x4007d0];
    UnkSndMap_l102a40<u32> sounds;  // 0x4007d0
    u8 pad_0x400818[0x400880 - 0x400818];
    UnkSndMap_l102a40<u64>* resources;  // 0x400880
};
static_assert(__builtin_offsetof(UnkSndSys_l102a40, resources) == 0x400880, "layout");
