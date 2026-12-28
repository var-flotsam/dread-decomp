#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The type the derived classes' overrides pass (CEmmyLabAIComponent_StateChange_A2_b70.cpp).
struct UnkEmmyLabMark_A2_b70 {
    f32 x, y, z;
    bool marked;
    bool active;        // 0xd: fn_71004f7570's state
    bool out_of_range;  // 0xe
};
