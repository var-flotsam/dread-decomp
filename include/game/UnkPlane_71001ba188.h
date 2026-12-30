#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A plane as fn_71001ba188 tests points against it: three words multiplied with the point's and an s64
// added to the sum.
struct UnkPlane_71001ba188 {
    s32 nx;
    s32 ny;
    s32 nz;
    s32 pad_0xc;
    s64 d;
};
static_assert(sizeof(UnkPlane_71001ba188) == 0x18, "UnkPlane_71001ba188 layout");
