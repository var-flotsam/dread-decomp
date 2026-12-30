// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): pulls the ends of a magnet wall segment in
// along its direction, by an amount for each end judged by the slope of the polygon edges next to the given edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::math::CVector2D;
using polygon_edges::EdgeAt;
using polygon_edges::EdgeCount;

struct UnkStruct_0x48;

__attribute__((visibility("hidden"))) extern CVector2D g_unk_710164b3c0;

static const f32 kQuarterPi = 0.7853982f;

static inline void CopyPoint(CVector2D* to, const CVector2D& from) {
    to->x = from.x;
    to->y = from.y;
}

// Moving either end makes the segment's cached length (field_0x10) unknown again.
static inline void SetStart(UnkSegment2D* seg, const CVector2D& start) {
    CopyPoint(&seg->start, start);
    seg->field_0x10 = -1.0f;
}

static inline void SetEnd(UnkSegment2D* seg, const CVector2D& end) {
    CopyPoint(&seg->end, end);
    seg->field_0x10 = -1.0f;
}

// Whether there is an edge before edge `i`, or after it: always when they run round.
static inline bool HasPrevEdge(const UnkPolygon2D* polygon, u32 i) {
    return (i != 0) | (polygon->closed != 0);
}

static inline bool HasNextEdge(const UnkPolygon2D* polygon, u32 i) {
    return polygon->closed || i < EdgeCount(polygon) - 1;
}

// The edge after edge i; for the last edge of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge(const UnkPolygon2D* polygon, u32 i) {
    if (!polygon->closed && EdgeCount(polygon) - 1 <= i) {
        UnkSegment2D last = EdgeAt(polygon, i);
        return UnkSegment2D(last.end, last.end);
    }
    return EdgeAt(polygon, EdgeCount(polygon) - 1 == i ? 0 : i + 1);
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

UnkSegment2D fn_71009a79dc(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* edges, u32 index,
                           const CVector2D* dir) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(edges);
    UnkSegment2D result;  // field_0x14 is unset in the original
    SetStart(&result, seg->start);
    SetEnd(&result, seg->end);
    u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(polygon), index, &g_unk_710164b3c0);
    bool level = side == 0 || side == 2;
    f32 offset = seg->start.y < seg->end.y ? -13.5f : 13.5f;
    f32 startReach = offset + 50.0f;
    f32 endReach = 50.0f - offset;

    if (level) {
        if (HasNextEdge(polygon, index)) {
            const UnkSegment2D next = NextEdge(polygon, index);
            f32 reach;
            if (FindReachAhead(next, &reach))
                endReach = reach;
        }
        if (HasPrevEdge(polygon, index)) {
            const UnkSegment2D previous = EdgeAt(polygon, (index != 0 ? index : EdgeCount(polygon)) - 1);
            startReach = ReachBehind(previous, startReach);
        }
    } else {
        if (HasPrevEdge(polygon, index)) {
            const UnkSegment2D previous = EdgeAt(polygon, (index != 0 ? index : EdgeCount(polygon)) - 1);
            f32 reach;
            if (FindReachAhead(previous, &reach))
                startReach = reach;
        }
        if (HasNextEdge(polygon, index)) {
            const UnkSegment2D next = NextEdge(polygon, index);
            endReach = ReachBehind(next, endReach);
        }
    }

    CVector2D start = {startReach * dir->x + seg->start.x, startReach * dir->y + seg->start.y};
    SetStart(&result, start);
    CVector2D end = {seg->end.x - endReach * dir->x, seg->end.y - endReach * dir->y};
    SetEnd(&result, end);
    return result;
}
