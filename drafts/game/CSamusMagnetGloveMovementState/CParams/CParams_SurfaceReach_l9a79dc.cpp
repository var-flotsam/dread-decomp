// CSamusMagnetGloveMovementState::CParams unit: stretches a segment along a direction by how far the magnet
// surface reaches at each end, judged by the slope of the polygon edges next to the given edge.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "types.h"

struct UnkMagnetParams_l9a79dc;

__attribute__((visibility("hidden"))) extern base::math::CVector2D g_unk_710164b3c0;

static const f32 kQuarterPi = 0.7853982f;

static inline const base::math::CVector2D& Pt(const UnkPolyPoint108* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

static inline void CopyPoint(base::math::CVector2D* to, const base::math::CVector2D& from) {
    to->x = from.x;
    to->y = from.y;
}

// Moving either end makes the segment's cached length (field_0x10) unknown again.
static inline void SetStart(UnkSegment2D* seg, const base::math::CVector2D& start) {
    CopyPoint(&seg->start, start);
    seg->field_0x10 = -1.0f;
}

static inline void SetEnd(UnkSegment2D* seg, const base::math::CVector2D& end) {
    CopyPoint(&seg->end, end);
    seg->field_0x10 = -1.0f;
}

// The number of edges: one per point when they run round (the flag at 0x2c), one fewer otherwise.
static inline u32 EdgeCount(const UnkPolygon108* poly) {
    return poly->count - (!poly->open && poly->count != 0 ? 1 : 0);
}

// Whether there is an edge before edge `i`, or after it: always when they run round.
static inline bool HasPrevEdge(const UnkPolygon108* poly, u32 i) {
    bool wraps = poly->open != 0;
    return i != 0 || wraps;
}

static inline bool HasNextEdge(const UnkPolygon108* poly, u32 i) {
    if (poly->open)
        return true;
    return EdgeCount(poly) - 1 > i;
}

static inline u32 PrevEdge(const UnkPolygon108* poly, u32 i) {
    return (i == 0 ? EdgeCount(poly) : i) - 1;
}

static inline u32 NextEdge(const UnkPolygon108* poly, u32 i) {
    return EdgeCount(poly) - 1 == i ? 0 : i + 1;
}

// Edge `i`, which runs to the next point (the first after the last).
static inline UnkSegment2D Edge(const UnkPolygon108* poly, u32 i) {
    const UnkPolyPoint108* points = poly->points;
    const UnkPolyPoint108* current = &points[i];
    const UnkPolyPoint108* next = poly->count - 1 == i ? points : &points[i + 1];
    return UnkSegment2D(Pt(current), Pt(next));
}

static inline bool Near(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

// Finds how far the surface goes on over the next edge along the way: 100 when that edge faces straight down, 58
// when it is tilted by 45 degrees. A wall or any other slope has no reach of its own.
static inline bool FindReachAhead(const UnkSegment2D& edge, f32* reach) {
    UnkVec2Result normal = fn_7100125e78(&edge);
    if (Near(fabsf(Dot(normal, 1.0f, 0.0f)), 1.0f))
        return false;
    f32 down = Dot(normal, 0.0f, -1.0f);
    if (Near(down, 1.0f)) {
        *reach = 100.0f;
        return true;
    }
    if (Near(acosf(down), kQuarterPi)) {
        *reach = 58.0f;
        return true;
    }
    return false;
}

// The reach at the other end: the same edges give 36.5, and any other leaves it unchanged.
static inline f32 ReachBehind(const UnkSegment2D& edge, f32 reach) {
    UnkVec2Result normal = fn_7100125e78(&edge);
    if (!Near(fabsf(Dot(normal, 1.0f, 0.0f)), 1.0f)) {
        f32 down = Dot(normal, 0.0f, -1.0f);
        if (Near(down, 1.0f))
            reach = 36.5f;
        else if (Near(acosf(down), kQuarterPi))
            reach = 36.5f;
    }
    return reach;
}

UnkSegment2D fn_71009a79dc(const UnkMagnetParams_l9a79dc* self, const UnkSegment2D& segment,
                           const UnkPolygon108* poly, u32 index, const base::math::CVector2D& dir) {
    UnkSegment2D result;
    SetStart(&result, segment.start);
    SetEnd(&result, segment.end);
    u32 side = fn_71001186d8(poly, index, &g_unk_710164b3c0);
    bool level = side == 0 || side == 2;
    f32 offset = segment.start.y < segment.end.y ? -13.5f : 13.5f;
    f32 startReach = offset + 50.0f;
    f32 endReach = 50.0f - offset;

    if (level) {
        if (HasNextEdge(poly, index)) {
            f32 reach;
            if (FindReachAhead(Edge(poly, NextEdge(poly, index)), &reach))
                endReach = reach;
        }
        if (HasPrevEdge(poly, index))
            startReach = ReachBehind(Edge(poly, PrevEdge(poly, index)), startReach);
    } else {
        if (HasPrevEdge(poly, index)) {
            f32 reach;
            if (FindReachAhead(Edge(poly, PrevEdge(poly, index)), &reach))
                startReach = reach;
        }
        if (HasNextEdge(poly, index))
            endReach = ReachBehind(Edge(poly, NextEdge(poly, index)), endReach);
    }

    base::math::CVector2D start = {startReach * dir.x + segment.start.x, startReach * dir.y + segment.start.y};
    SetStart(&result, start);
    base::math::CVector2D end = {segment.end.x - endReach * dir.x, segment.end.y - endReach * dir.y};
    SetEnd(&result, end);
    return result;
}
