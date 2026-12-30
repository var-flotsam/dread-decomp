#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the pointers of the array fn_71007c5544 takes point to.
struct UnkObject_71007c5544 {
    u8 pad_0x0[0x484];
    f32 weight;  // 0x484

    f32 GetWeight() const { return weight; }
    void SetWeight(f32 value) { weight = value; }
};
