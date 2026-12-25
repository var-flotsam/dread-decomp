// base::spatial::CPolygonCollection2D's unit (109): whether a probe lies inside the edge a handle names (bits 16
// to 30 the polygon, the low 16 bits a vertex) or, at either end of it, points into the corner there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/CPolygonCollection2D.h"

#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// A probe: a position and, at 0xc, a direction.
struct UnkPolygonProbe {
    UnkVec2Result pos;
    f32 field_0x8;
    CVector2D dir;
};

f32 fn_71001261ac(const UnkSegment2D* seg, UnkVec2Result point);
bool PolygonHasAdjacentEdgeAlongDirection(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir);
UnkSegment2D GetAdjacentPolygonEdgeAlongDirection(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir, u32* a,
                                                  u32* b);

inline UnkVec2Result Difference_l1244ac(const CVector2D& a, const CVector2D& b) {
    return UnkVec2Result(a.x - b.x, a.y - b.y);
}

static inline void Assign(UnkSegment2D* to, const UnkSegment2D& from) {
    fn_7100125b44(to, &from);
}

static inline f32 LongerSide(f32 x, f32 y) {
    x = fabsf(x);
    y = fabsf(y);
    return x < y ? y : x;
}

// The edge that follows the vertex along `dir`, or the vertex's own.
static inline UnkSegment2D FollowingEdge(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result& dir) {
    u32 a, b;
    if (!PolygonHasAdjacentEdgeAlongDirection(polygon, vertex, &dir))
        return polygon_edges::EdgeAt(polygon, vertex);
    return GetAdjacentPolygonEdgeAlongDirection(polygon, vertex, &dir, &a, &b);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71001244ac(UnkPolygonCollection2D* self, u32 handle, const UnkPolygonProbe* probe) {
    u32 index = (handle >> 16) & 0x7fff;
    u32 vertex = handle & 0xffff;
    UnkSegment2D edge = polygon_edges::EdgeAt(&self->polygons[index], vertex);
    f32 along = fn_71001261ac(&edge, UnkVec2Result(probe->pos.x, probe->pos.y));
    if (along <= 0.99999f && along >= 0.00001f)
        return true;
    UnkVec2Result normal = fn_7100125e78(&edge);
    f32 back_x = -probe->dir.x;
    f32 back_y = -probe->dir.y;
    UnkVec2Result run(0.0f, 0.0f);
    UnkSegment2D next;
    next.start = CVector2D();
    next.end = CVector2D();
    next.field_0x10 = -1.0f;
    UnkVec2Result ahead(0.0f, 0.0f);
    if (along > 0.99999f) {
        run = Difference_l1244ac(edge.end, edge.start);
        Assign(&next, FollowingEdge(self->Find(handle), vertex, run));
        ahead = Difference_l1244ac(next.end, next.start);
    } else {
        run = Difference_l1244ac(edge.start, edge.end);
        Assign(&next, FollowingEdge(self->Find(handle), vertex, run));
        ahead = Difference_l1244ac(next.start, next.end);
    }
    f32 turn = ahead.x * normal.x + ahead.y * normal.y;
    s32 side = (turn > 0.0f) - (turn < 0.0f);
    f32 sign = side != 0 ? f32(side) : 1.0f;
    if (!((ahead.x * back_x + ahead.y * back_y) * sign >= LongerSide(ahead.x, ahead.y) * -0.1f))
        return false;
    return sign * (run.x * back_x + run.y * back_y) <= LongerSide(run.x, run.y) * 0.1f;
}
