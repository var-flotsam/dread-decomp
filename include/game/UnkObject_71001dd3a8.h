#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

// The object at +0x170 of the one the render pass owner of unit 260 (tools/tu_map.py) holds at +0xf8:
// fn_71001dd3a8 and fn_71001ddc00 hand inverses made from copies of its matrices to their passes as "g_mViewInv"
// and "g_mProjInv".
struct UnkObject_71001dd3a8 {
    u8 pad_0x0[0x20];
    base::math::Matrix44 view;        // 0x20
    base::math::Matrix44 projection;  // 0x60
    u8 pad_0xa0[0xc];
    f32 field_0xac;
    bool field_0xb0;
};
