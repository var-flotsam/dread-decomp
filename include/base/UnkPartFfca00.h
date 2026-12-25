#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2640.h"

struct UnkPartFfca00 {
    u64 unk_0x0[5];
    UnkPartFfca00& operator=(const UnkPartFfca00& other) {
        fn_7100ffbad8(this, &other);
        return *this;
    }
};
