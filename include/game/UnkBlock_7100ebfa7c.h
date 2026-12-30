#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
// game/UnkNavProbeResult.h describes the same result with 2D points.
struct UnkBlock_7100ebfa7c {
    u16 cell;
    u8 side;
    base::math::CVector3D point;
    base::math::CVector3D field_0x10;
    base::math::CVector3D field_0x1c;
    f32 fraction;  // how far along the sweep the hit is
    f32 field_0x2c;

    UnkBlock_7100ebfa7c()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkBlock_7100ebfa7c) == 0x30, "UnkBlock_7100ebfa7c layout");
