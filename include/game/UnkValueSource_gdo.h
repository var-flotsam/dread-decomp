#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkValueSet_gdo.h"
#include "types.h"

struct UnkValueSource_gdo {
    void* holder;
    UnkValueSet_gdo* set;
    u8 unk_0x10[4];
    s32 kind;
};
