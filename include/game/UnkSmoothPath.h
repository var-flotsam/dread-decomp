#pragma once

// A path through points, with the points its cubics take between them (unit 2562 of tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// The point on the path at `t` of its length (0 to 1).
base::math::Vector3 fn_7100e2be9c(const UnkSmoothPath* self, f32 t);
