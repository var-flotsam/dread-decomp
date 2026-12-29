#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFXEffectList_l153c6c.h"
#include "types.h"

struct UnkFXComponent_l153c6c {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0xc];
    UnkFXEffectList_l153c6c effects;  // 0x50
};
