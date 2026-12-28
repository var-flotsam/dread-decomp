// UnkTU365 (navmesh::CNavMeshGenerator): whether two outlines' edges meet without a reflex turn: each
// outline's previous edge must not point behind the other's next edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector2D;

static inline const CVector2D& XY(const UnkTilePoint& p) {
    return reinterpret_cast<const CVector2D&>(p);
}

// An open outline has one edge fewer than it has points.
static inline u32 EdgeCount(const UnkTileOutline* outline) {
    bool open = reinterpret_cast<const u8&>(outline->field_0x2c) == 0;
    u32 count = outline->points.count;
    bool nonempty = count != 0;
    return count - static_cast<u32>(nonempty & open);
}

static inline UnkSegment2D Edge(const UnkTileOutline* outline, u32 i) {
    const UnkTilePoint* points = outline->points.data;
    return UnkSegment2D(XY(points[i]), XY(outline->points.count - 1 == i ? points[0] : points[i + 1]));
}

// Scales `v` to unit length, leaving a zero vector as it is.
static inline void NormalizeByReciprocal(CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

// Whether the reverse of `prev` does not point behind `normal`.
static inline bool Faces(const UnkSegment2D& prev, const UnkVec2Result& normal) {
    CVector2D back = prev.start - prev.end;
    NormalizeByReciprocal(back);
    f32 dot = back.x * normal.x + back.y * normal.y;
    return dot >= 0.0f || IsNear(dot, 0.0f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71002a25f0(UnkNoArg, const UnkTileOutline* a, u32 edge_a, const UnkTileOutline* b, u32 edge_b) {
    if (a == b)
        return false;
    u32 next_a = EdgeCount(a) - 1 == edge_a ? 0 : edge_a + 1;
    u32 next_b = EdgeCount(b) - 1 == edge_b ? 0 : edge_b + 1;
    UnkSegment2D next_edge_a = Edge(a, next_a);
    UnkSegment2D next_edge_b = Edge(b, next_b);
    u32 prev_a = (edge_a == 0 ? EdgeCount(a) : edge_a) - 1;
    u32 prev_b = (edge_b == 0 ? EdgeCount(b) : edge_b) - 1;
    UnkSegment2D prev_edge_a = Edge(a, prev_a);
    UnkSegment2D prev_edge_b = Edge(b, prev_b);
    return Faces(prev_edge_a, fn_7100125e78(&next_edge_b)) &&
           Faces(prev_edge_b, fn_7100125e78(&next_edge_a));
}
