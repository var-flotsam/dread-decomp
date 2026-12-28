// Unit 365 (navmesh::CNavMeshGenerator): copies an outline's edges, snapped to the grid, onto the end of another
// one; an edge along an axis that runs along a mesh-splitting actor is also cut every 100 units.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkQuery_l28a764;
struct UnkSegment2D_71001262e0;
struct UnkVec3_71003e6530;

extern const f32 g_unk_7101648c88;  // the size of a grid cell

bool fn_710028a764(UnkNoArg, const UnkQuery_l28a764* query);

// `v` rounded to the nearest multiple of the grid.
static inline f32 Snap_7100289fdc(f32 v) {
    const f32 grid = g_unk_7101648c88;
    f32 a = __builtin_fabsf(v);
    f32 down = grid * (f32)(s32)(a / grid);
    f32 r = a - down > grid * 0.5f ? grid + down : down;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline CVector2D SnapPoint_7100289fdc(const CVector2D& p) {
    return CVector2D{Snap_7100289fdc(p.x), Snap_7100289fdc(p.y)};
}

// `v` rounded toward zero to a multiple of 100.
static inline f32 Truncate_7100289fdc(f32 v) {
    f32 steps = v / 100.0f;
    return (steps > 0.0f ? floorf(steps) : ceilf(steps)) * 100.0f;
}

static inline bool WithinOne_7100289fdc(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}
inline bool IsNearPoint_7100289fdc(const CVector2D& a, const CVector2D& b) {
    return WithinOne_7100289fdc(a.x, b.x) && WithinOne_7100289fdc(a.y, b.y);
}
inline bool IsSamePoint_7100289fdc(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

static inline bool HasEdges_7100289fdc(const UnkPolygon2D* outline) {
    return polygon_edges::EdgeCount(outline) != 0;
}

// Appends a point to the outline, unless its last edge ends within one unit of it.
static inline void AddPoint_7100289fdc(UnkPolygon2D* outline, const CVector2D& point) {
    if (HasEdges_7100289fdc(outline)) {
        UnkSegment2D last = polygon_edges::EdgeAt(outline, polygon_edges::EdgeCount(outline) - 1);
        if (IsNearPoint_7100289fdc(point, last.end))
            return;
    }
    UnkTilePoint vertex = {point.x, point.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&vertex));
}

// Whether the segment runs along an actor that splits the mesh.
static inline bool IsSplit_7100289fdc(const UnkSegment2D& segment) {
    return fn_710028a764(UnkNoArg(), reinterpret_cast<const UnkQuery_l28a764*>(&segment));
}

static inline bool Contains_7100289fdc(const UnkSegment2D& segment, const CVector2D& point) {
    return IsNear(fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&segment), &point, nullptr, nullptr),
                  0.0f);
}

static inline CVector2D Direction_7100289fdc(const UnkSegment2D& segment) {
    CVector2D dir = segment.end - segment.start;
    f32 length = Length(dir);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        dir.x *= inverse;
        dir.y *= inverse;
    }
    return dir;
}

void fn_7100289fdc(UnkTileOutline* source, UnkTileOutline* target, bool add_start, bool add_end) {
    auto* from = reinterpret_cast<UnkPolygon2D*>(source);
    auto* to = reinterpret_cast<UnkPolygon2D*>(target);
    u32 count = polygon_edges::EdgeCount(from);
    for (u32 i = 0; i < count; ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(from, i);
        UnkSegment2D snapped(SnapPoint_7100289fdc(edge.start), SnapPoint_7100289fdc(edge.end));
        if (i != 0 || add_start)
            AddPoint_7100289fdc(to, snapped.start);

        CVector2D dir = Direction_7100289fdc(snapped);
        if (IsNear(dir.x, 1.0f) && IsNear(dir.y, 0.0f) && IsSplit_7100289fdc(snapped)) {
            CVector2D point = {Truncate_7100289fdc(snapped.start.x), snapped.start.y};
            for (;;) {
                point.x += 100.0f;
                if (!Contains_7100289fdc(snapped, point))
                    break;
                if (!IsSamePoint_7100289fdc(point, snapped.start) && !IsSamePoint_7100289fdc(point, snapped.end))
                    AddPoint_7100289fdc(to, point);
            }
        }
        if (IsNear(dir.x, 0.0f) && IsNear(dir.y, 1.0f) && IsSplit_7100289fdc(snapped)) {
            CVector2D point = {snapped.start.x, Truncate_7100289fdc(snapped.start.y)};
            for (;;) {
                point.y += 100.0f;
                if (!Contains_7100289fdc(snapped, point))
                    break;
                if (!IsSamePoint_7100289fdc(point, snapped.start) && !IsSamePoint_7100289fdc(point, snapped.end))
                    AddPoint_7100289fdc(to, point);
            }
        }

        if (!add_end && i == count - 1)
            continue;
        AddPoint_7100289fdc(to, snapped.end);
    }
}
