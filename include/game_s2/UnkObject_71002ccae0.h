#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/UnkTwoStepStrId.h"
#include "game_s2/UnkTarget.h"
#include "types.h"

struct UnkObject_71002ccae0 {
    u8 pad_0x0[8];
    void* field_0x8;
    u32 field_0x10;
    u32 field_0x14;
    u8 pad_0x18[0x10];
    UnkTarget* field_0x28;
    UnkStrIdTwoStep field_0x30;
    u8 pad_0x38[0x18];
    u32 field_0x50;
};
