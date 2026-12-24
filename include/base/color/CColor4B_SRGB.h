// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// base::color::CColor4B_SRGB, a color in four bytes: the reflected primitive type of that name (its descriptor in
// src/reflection_types/primitive_types_00.cpp gives the size), held by CFadeScreenTrack's vColorStart and vColorEnd.
#include "types.h"

namespace base::color {

struct CColor4B_SRGB {
    // The four channels packed. CFadeScreenTrack's reflection gives 0 as the default its fade starts from and
    // 0xff000000 as the one it ends at. The name is inferred.
    u32 value;
};
static_assert(sizeof(CColor4B_SRGB) == 0x4, "base::color::CColor4B_SRGB size");

}  // namespace base::color
