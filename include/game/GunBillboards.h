#pragma once

// What CGun's header needs beyond the reflected types: the billboards a gun draws. No RTTI, reflected type or
// string names either type; the names are inferred from use.
#include <array>

#include "base/color/CColor4F.h"
#include "base/math/CVector.h"
#include "types.h"

// The scene node a gun adds to the render manager for a billboard, with the billboard at +0x128 (created by
// fn_71008366fc). Only pointers to it are used here.
struct BillboardNode;

// One quad of a billboard, as the billboard's drawing reads it (fn_71001b5348): its corners are placed around
// `position`.
struct BillboardInstance {
    base::math::CVector3D position;
    base::color::CColor4F color;
    f32 field_0x1c;
    u8 field_0x20[4];  // four flags or small numbers; the drawing tests the last two
    bool field_0x24;
};
static_assert(sizeof(BillboardInstance) == 0x28, "BillboardInstance layout");
