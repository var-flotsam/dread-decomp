// From unit 108 of data/tu_map.csv (0x7100110c54-0x71001239b0, initialiser fn_7100122e30, no class
// hint), next to base::spatial::CPolygonCollection2D's: the nearest edge of a 2D polygon (its
// 0x48-byte layout is in include/base/spatial/UnkPolygon2D.h) to a point, with an
// optional filter on the closest points and a callback for every edge measured.
// Holds fn_7100117f98 (the distance) and fn_7100117ba0 (the squared distance), and the bounding box
// update fn_7100119b88.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <functional>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU108.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// A filter on a candidate closest point, and a callback for each edge (its index and segment).

struct UnkSegment2D_71001262e0;  // a segment's two points (src/game/malloc/fn_71001262e0.cpp)

// A point that is copied word by word.
struct Point_7100117ba0 {
    f32 x;
    f32 y;

    Point_7100117ba0(f32 x, f32 y) : x(x), y(y) {}
    Point_7100117ba0(const Point_7100117ba0& o) { *this = o; }
    Point_7100117ba0& operator=(const Point_7100117ba0& o) {
        reinterpret_cast<u32&>(x) = reinterpret_cast<const u32&>(o.x);
        reinterpret_cast<u32&>(y) = reinterpret_cast<const u32&>(o.y);
        return *this;
    }
};

// The edge from vertex i to the next one (the first after the last).
static inline UnkSegment2D EdgeAt(const UnkPolygon2D* polygon, u32 i) {
    const CVector2D& start = polygon->vertices[i].pos;
    const CVector2D& end = polygon->count - 1 == i ? polygon->vertices[0].pos : polygon->vertices[i + 1].pos;
    return UnkSegment2D(start, end);
}

// Whether edge `i` closes a closed polygon while the first edge is the one kept.
static inline bool IsClosingEdge(const UnkPolygon2D* polygon, u32 i, const s32* edge) {
    if (polygon->closed && (i == polygon->count - 1) & (*edge == 0))
        return true;
    return false;
}

static inline u32 EdgeCount(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

// The nearest edge to `point` among those whose closest point passes `filter`: its index (-1 for
// none), where along it the closest point lies (0 to 1), that point and the squared distance (each
// out parameter but the index optional). An edge as near as the one kept (within 0.001) replaces it
// when `flag` differs from whether it is the closing edge of a closed polygon with the first edge
// kept so far.
// NON_MATCHING(minor): the edge's index and the next one are in x21 and x20 in the other order; proved equivalent by
// tools/equiv_test.py.
void fn_7100117ba0(const UnkPolygon2D* polygon, const CVector2D* point, s32* edge, f32* t, CVector2D* closest,
                   f32* distance, bool flag, UnkPointFilter filter, UnkEdgeVisitor visit) {
    *edge = -1;
    *t = 0.0f;
    UnkSegment2D best;
    best.start.x = 0.0f;
    best.start.y = 0.0f;
    best.end.x = 0.0f;
    best.end.y = 0.0f;
    best.field_0x10 = -1.0f;
    f32 best_distance = 3.4028235e38f;
    Point_7100117ba0 best_point(0.0f, 0.0f);
    for (u32 i = 0; i < EdgeCount(polygon); ++i) {
        UnkSegment2D seg = EdgeAt(polygon, i);
        if (visit)
            visit(i, seg);
        CVector2D c = {0.0f, 0.0f};
        f32 d = fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&seg), point, &c, nullptr);
        if (d <= best_distance && (!filter || filter(c))) {
            if (d < best_distance ||
                (d + 0.001f >= best_distance && d - 0.001f <= best_distance &&
                 flag != IsClosingEdge(polygon, i, edge))) {
                *edge = i;
                fn_7100125b44(&best, &seg);
                best_point = reinterpret_cast<const Point_7100117ba0&>(c);
                best_distance = d;
            }
        }
    }
    if (*edge != -1) {
        if (closest)
            *reinterpret_cast<Point_7100117ba0*>(closest) = best_point;
        f32 length = fn_7100125fbc(&best);
        f32 r;
        if (length > 1.1920929e-07f) {
            const Point_7100117ba0 along(best_point.x - best.start.x, best_point.y - best.start.y);
            r = sqrtf(along.x * along.x + along.y * along.y) / length;
        } else {
            r = 0.0f;
        }
        *t = r;
    }
    if (distance)
        *distance = best_distance;
}

// fn_7100117ba0 with the distance itself.
void fn_7100117f98(const UnkPolygon2D* polygon, const CVector2D* point, s32* edge, f32* t, CVector2D* closest,
                   f32* distance, bool flag, UnkPointFilter filter, UnkEdgeVisitor visit) {
    fn_7100117ba0(polygon, point, edge, t, closest, distance, flag, filter, visit);
    if (distance)
        *distance = sqrtf(*distance);
}

// Finds the edge nearest `point` and, when the closest point is at an edge's end, reports the neighbouring
// edge that shares it (`out_edge`) and which of its ends that is (`out_end`, 1 for its end, 0 for its start).
// The empty callbacks need no destruction after the call: the query is in this unit, so the compiler
// knows it leaves them empty.
bool FindNearestPolygonEdgeAndAdjacentEdgeAtVertex(const UnkPolygon2D* polygon, const CVector2D* point, s32* edge,
                                                   f32* t, CVector2D* closest, f32* distance, s32* out_edge,
                                                   f32* out_end) {
    CVector2D found = {};
    fn_7100117ba0(polygon, point, edge, t, &found, distance, false, nullptr, nullptr);
    if (closest)
        closest->x = found.x, closest->y = found.y;
    if (!out_edge || !out_end)
        return false;
    f32 lo = *t - 0.001f;
    f32 hi = *t + 0.001f;
    if (hi >= 0.0f && lo <= 0.0f) {
        s32 e = *edge;
        if (e == 0)
            e = EdgeCount(polygon);
        *out_edge = e - 1;
        *out_end = 1.0f;
        return true;
    } else {
        if (!(hi >= 1.0f && lo <= 1.0f))
            return false;
        s32 e = *edge;
        *out_edge = (EdgeCount(polygon) - 1 == e) ? 0 : e + 1;
        *out_end = 0.0f;
        return true;
    }
}

// Recomputes the polygon's bounding box from its vertices (an empty polygon gets an inverted one) and
// marks it current.
void fn_7100119b88(UnkPolygon2D* self) {
    self->box_min.x = 3.4028235e+38f;
    self->box_min.y = 3.4028235e+38f;
    self->box_max.x = -3.4028235e+38f;
    self->box_max.y = -3.4028235e+38f;
    // Each corner is rebuilt from the vertex and stored whole on every pass; the stores may alias the
    // vertices (through references to the vectors), so the vertex is read again for the second.
    CVector2D& lo = self->box_min;
    CVector2D& hi = self->box_max;
    for (UnkPolygonVertex *v = self->vertices, *end = v + self->count; v != end; ++v) {
        const CVector2D& p = v->pos;
        f32 px = p.x;
        f32 py = p.y;
        f32 lx = lo.x < px ? lo.x : px;
        f32 ly = lo.y < py ? lo.y : py;
        lo.x = lx;
        lo.y = ly;
        px = p.x;
        py = p.y;
        f32 hx = hi.x > px ? hi.x : px;
        f32 hy = hi.y > py ? hi.y : py;
        hi.x = hx;
        hi.y = hy;
    }
    self->box_dirty = false;
}
