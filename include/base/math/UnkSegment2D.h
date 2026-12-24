#pragma once

// A 2D segment: start and end points, then one more word. fn_7100125b1c builds one from the two
// points; fn_7100125c64 (defined in src/game/malloc/fn_7100125c64.cpp) tests whether a point lies on it.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/math/CVector.h"
#include "types.h"

struct UnkSegment2D {
    base::math::CVector2D start;
    base::math::CVector2D end;
    f32 field_0x10;

    UnkSegment2D() = default;
    // Bound to the original's constructor, fn_7100125b1c (its definition is generated, src/lifted/).
    UnkSegment2D(const base::math::CVector2D& s, const base::math::CVector2D& e) asm("fn_7100125b1c");
};
static_assert(sizeof(UnkSegment2D) == 0x14, "UnkSegment2D layout");

// The result type of fn_7100125e78, returned through x8 because the original's copy constructor is
// not trivial.
struct UnkVec2Result {
    f32 x;
    f32 y;
    UnkVec2Result(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2Result(const UnkVec2Result& o) : x(o.x), y(o.y) {}
};

// The segment's unit normal: the direction turned a quarter turn counter-clockwise, or zero for a
// degenerate segment. Defined in src/game/malloc/fn_7100125e78.cpp.
UnkVec2Result fn_7100125e78(const UnkSegment2D* seg);

// `v` turned by `angle` (radians) in the plane (src/game_s1/fn_7100078c9c.cpp).
UnkVec2Result RotateVec2ByAngle(const UnkVec2Result& v, f32 angle);

// Whether the point is within `tolerance` of the segment's line and its projection falls on the segment.
// `extended` also takes a projection up to a tenth of the length past either end, or one whose dot product
// with the segment (projection times length) is between -tolerance and the length plus the tolerance. A
// segment whose squared length is at most 0.001 takes only a point within 0.001 of `start` in x and in y,
// whatever the tolerance.
bool fn_7100125c64(const UnkSegment2D* seg, const base::math::CVector2D* point, bool extended, f32 tolerance);

// The segment's length, computed on first use and cached in field_0x10 (src/game/malloc/fn_7100125fbc.cpp).
f32 fn_7100125fbc(const UnkSegment2D* seg);
