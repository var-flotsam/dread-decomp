#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMusicState_b0217.h"

struct UnkMusicMgr_b0217 {
    u8 pad_0x0[0x2f8];
    UnkMusicState_b0217* field_0x2f8;
    u8 pad_0x300[0x8c];
    s32 field_0x38c;
    u8 pad_0x390[0xb88];
};
