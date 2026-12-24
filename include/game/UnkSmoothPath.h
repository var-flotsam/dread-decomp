#pragma once

// A smooth path through points (unit 2562 of tools/tu_map.py).
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkSmoothPath {
    f32 tension;  // 0x0
    f32 length;   // 0x4
    base::global::CRntVector<base::math::Vector3> points;    // 0x8
    base::global::CRntVector<base::math::Vector3> source;    // 0x30
    base::global::CRntVector<base::math::Vector3> controls;  // 0x58

    UnkSmoothPath() : points(0xf), source(0xf), controls(0xf) {}
    ~UnkSmoothPath() {
        controls.Free();
        source.Free();
        points.Free();
    }
};
static_assert(sizeof(UnkSmoothPath) == 0x80, "path layout");

// Builds the path through `input` (at least three points, else false).
bool fn_7100e2afe8(UnkSmoothPath* self, const base::global::CRntVector<base::math::Vector3>* input, f32 tension);
