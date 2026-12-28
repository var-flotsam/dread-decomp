// Unit 365: whether a traced outline can be added to a set: it encloses an area, does not retrace itself and is
// not in the set yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPathCopy_b0255;
struct UnkPolygon_l28f12c;
struct UnkPolygonSet_l28f12c;
struct UnkVec4fE;

static inline bool WithinOne_71002a4814(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

// Whether `a` lies within one unit of `b` on both axes.
inline bool IsNearPoint_71002a4814(const CVector2D& a, const CVector2D& b) {
    return WithinOne_71002a4814(a.x, b.x) && WithinOne_71002a4814(a.y, b.y);
}

static inline bool SameEdge_71002a4814(const UnkSegment2D& a, const UnkSegment2D& b) {
    return fn_7100125b70(reinterpret_cast<const UnkVec4fE*>(&a), reinterpret_cast<const UnkVec4fE*>(&b));
}

// The edge after edge i; for the last edge of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge_71002a4814(const UnkPolygon2D* p, u32 i) {
    if (p->closed || i < polygon_edges::EdgeCount(p) - 1)
        return polygon_edges::EdgeAt(p, i == polygon_edges::EdgeCount(p) - 1 ? 0 : i + 1);
    UnkSegment2D last = polygon_edges::EdgeAt(p, i);
    return UnkSegment2D(last.end, last.end);
}

// The direction from one point to another, or zero when they are the same.
static inline CVector2D Direction_71002a4814(const UnkSegment2D& edge) {
    CVector2D dir = edge.end - edge.start;
    f32 length = Length(dir);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        dir.x *= inverse;
        dir.y *= inverse;
    }
    return dir;
}

// Whether the two edges run between the same two points in opposite directions.
static inline bool IsReverse_71002a4814(const UnkSegment2D& a, const UnkSegment2D& b) {
    return IsNearPoint_71002a4814(a.start, b.end) && IsNearPoint_71002a4814(b.start, a.end);
}

// Whether no edge of the polygon turns straight back on the one before it.
static inline bool GoesOn_71002a4814(const UnkPolygon2D* self) {
    bool turns = true;
    for (u32 i = 0; i < polygon_edges::EdgeCount(self); ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(self, i);
        UnkSegment2D next = NextEdge_71002a4814(self, i);
        if (IsNearPoint_71002a4814(edge.start, next.end))
            return false;
        CVector2D dir = Direction_71002a4814(edge);
        CVector2D next_dir = Direction_71002a4814(next);
        bool forward = !IsNear(Dot(dir, next_dir), -1.0f);
        turns &= forward;
        if (!forward)
            break;
    }
    return turns;
}

bool fn_71002a4814(UnkNoArg, UnkPolygon_l28f12c* outline, UnkPolygonSet_l28f12c* polygons) {
    auto* self = reinterpret_cast<UnkPolygon2D*>(outline);
    auto* set = reinterpret_cast<UnkPolygonCollection2D*>(polygons);
    if (polygon_edges::EdgeCount(self) == 2)
        return false;

    if (self->box_dirty)
        fn_7100119b88(self);
    CVector2D size = self->box_max - self->box_min;
    if (IsNear(size.x, 0.0f) || IsNear(size.y, 0.0f))
        return false;

    // An outline whose every edge is its own reverse has no area. (The inner loop never uses its own index.)
    bool distinct = false;
    for (u32 i = 0; i < polygon_edges::EdgeCount(self); ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(self, i);
        bool reversed = false;
        for (u32 j = 0; j < polygon_edges::EdgeCount(self); ++j)
            reversed |= SameEdge_71002a4814(
                edge, UnkSegment2D(polygon_edges::EdgeAt(self, i).end, polygon_edges::EdgeAt(self, i).start));
        distinct |= !reversed;
        if (!reversed)
            break;
    }
    if (!distinct)
        return false;

    for (UnkPolygon2D* it = set->polygons; it != set->polygons + set->count; ++it)
        if (fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(it), self))
            return false;

    if (!GoesOn_71002a4814(self))
        return false;
    // Nor may two edges run between the same two points in opposite directions.
    bool simple = true;
    for (u32 i = 0; i < polygon_edges::EdgeCount(self); ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(self, i);
        for (u32 j = i + 1; j < polygon_edges::EdgeCount(self); ++j) {
            UnkSegment2D other = polygon_edges::EdgeAt(self, j);
            if (IsReverse_71002a4814(edge, other)) {
                simple = false;
                break;
            }
        }
    }
    return simple;
}
