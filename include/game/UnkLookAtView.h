#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// A view object as fn_71001ba980, fn_71001ba864 and fn_71001b7eb4 are given it: a point (+0xa8), the direction from it
// to a second point (+0xd8) and the distance between the two (at least 1). UnkXformTarget (game/UnkXformNode.h) is
// another view of one.
struct UnkLookAtView {
    u8 pad_0x0[0x9c];
    f32 distance;  // 0x9c, at least 1
    u8 pad_0xa0[0x8];
    base::math::Vector3 field_0xa8;
    base::math::Vector3 dir;  // 0xb4, unit length
    u8 pad_0xc0[0x18];
    base::math::Vector3 field_0xd8;
    u8 pad_0xe4[0x198];
    bool field_0x27c;
    u8 pad_0x27d;
    bool field_0x27e;
};
static_assert(__builtin_offsetof(UnkLookAtView, field_0x27e) == 0x27e, "UnkLookAtView layout");
