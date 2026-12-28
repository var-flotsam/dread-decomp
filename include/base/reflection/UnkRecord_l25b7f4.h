#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "types.h"

struct UnkRecord_l25b7f4 {
    void** vtable;
    u8 pad_0x8[0x58];
    ~UnkRecord_l25b7f4() { fn_7100262dd4(reinterpret_cast<char*>(this)); }
};
