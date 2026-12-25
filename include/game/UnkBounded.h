#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Vector3; }

struct UnkBounded {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual base::math::Vector3 GetMin();
    virtual base::math::Vector3 GetMax();
    u8 pad_0x8[0x18];
    s32 min_x10, min_y10, min_z10;
    s32 max_x10, max_y10, max_z10;
};
