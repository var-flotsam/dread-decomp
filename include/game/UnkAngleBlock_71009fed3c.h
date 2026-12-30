#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

class CShotLaunchConfig;

// What fn_71009fed3c works out before it tries the two angles.
struct UnkAngleBlock_71009fed3c {
    const CShotLaunchConfig* config;
    base::math::Vector3 field_0x8;
    f32 min_angle;    // 0x14
    f32 max_angle;    // 0x18
    bool field_0x1c;  // brings the angle between the limits
    f32 field_0x20;
    f32 field_0x24;
    base::math::Vector3 field_0x28;
    base::math::Vector3 field_0x34;
    bool field_0x40;
    bool field_0x41;
    f32 field_0x44;
    f32 field_0x48;
    f32 a;            // 0x4c: of a * x * x + b * x + c, where x is the angle's squared cosine
    f32 b;            // 0x50
    bool field_0x54;  // tries the angle's trajectory before the limits too
};
static_assert(__builtin_offsetof(UnkAngleBlock_71009fed3c, field_0x54) == 0x54, "UnkAngleBlock_71009fed3c layout");
