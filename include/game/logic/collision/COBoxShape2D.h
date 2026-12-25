#pragma once

// COBoxShape2D: functions of this translation unit that other files call (tools/tu_map.py unit 2516,
// 0x7100d6736c-0x7100d6936c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// What the rotated shape is built from: its centre, its rotation, its two extents and its angle.
struct UnkRotatedShapeDesc_a48fe0 {
    base::math::CVector2D center;  // 0x0
    base::math::CVector2D axis_x;  // 0x8
    base::math::CVector2D axis_y;  // 0x10
    base::math::CVector2D size;    // 0x18
    f32 angle;                     // 0x20
    u32 field_0x24;                // 0x24
};

struct UnkRotatedShape_a48fe0;
void fn_7100d68324(UnkRotatedShape_a48fe0* self, const UnkRotatedShapeDesc_a48fe0* desc);
void fn_7100d6845c(UnkRotatedShape_a48fe0* self);
void fn_7100d682dc(void* shape);  // The OBOX2D shape's constructor.
