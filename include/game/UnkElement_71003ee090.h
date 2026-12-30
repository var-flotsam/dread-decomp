#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A 12-byte element of the arrays (base/global/CRntVector.h) fn_71003ee090 and fn_71003edea4 copy and
// fn_71003ee6b4 grows: two words that start at zero and one that starts at -1.
struct UnkElement_71003ee090 {
    f32 field_0x0 = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 field_0x8 = -1.0f;

    ~UnkElement_71003ee090() {}
};
