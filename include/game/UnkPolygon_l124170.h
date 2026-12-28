#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkPolygon_l124170 {
    base::global::CRntVector<base::math::Vector3> vertices{7};
    f32 field_0x28 = 0.0f;
    bool closed = false;  // 0x2c
    bool dirty = true;    // 0x2d
    u8 pad_0x2e[2];
    f32 min_x = 3.402823466e+38f;   // 0x30
    f32 min_y = 3.402823466e+38f;   // 0x34
    f32 max_x = -3.402823466e+38f;  // 0x38
    f32 max_y = -3.402823466e+38f;  // 0x3c
    u32 state = 0;                  // 0x40
    u32 pad_0x44;

    ~UnkPolygon_l124170() { vertices.Free(); }
};
static_assert(sizeof(UnkPolygon_l124170) == 0x48, "UnkPolygon_l124170 layout");
