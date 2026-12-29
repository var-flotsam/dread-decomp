#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkParamSlot_l5a5b98 {
    bool flag;
    u64 field_0x8;
    u64 field_0x10;

    void Clear() {
        flag = false;
        field_0x8 = 0;
        field_0x10 = 0;
    }
};
