// Unit 108: whether a point lies in a closed 2D polygon, or within a tolerance of its outline. Either counts the
// edges the point's horizontal crosses, or follows a ray through the middle of the first edge to the nearest edge
// it meets and looks at which side of it the point is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// Where two segments' lines meet: the parameters on each, and the point.
bool fn_7100126550(const UnkSegment2D* a, const UnkSegment2D* b, f32* s, f32* t, f32* u, CVector2D* point_a,
                   CVector2D* point_b);

struct UnkVec2_l116de0 {
    f32 x;
    f32 y;
    UnkVec2_l116de0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l116de0(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkVec2_l116de0(const UnkVec2_l116de0& o) : x(o.x), y(o.y) {}
    UnkVec2_l116de0& operator=(const UnkVec2_l116de0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
    UnkVec2_l116de0 operator+(const UnkVec2_l116de0& o) const { return UnkVec2_l116de0(x + o.x, y + o.y); }
    UnkVec2_l116de0 operator-(const UnkVec2_l116de0& o) const { return UnkVec2_l116de0(x - o.x, y - o.y); }
    UnkVec2_l116de0 operator*(f32 k) const { return UnkVec2_l116de0(x * k, y * k); }
};

inline bool IsOutside_l116de0(f32 hi, f32 v, f32 lo) {
    return v > hi || v < lo;
}

inline bool IsNear_l116de0(f32 center, f32 v, f32 distance) {
    return center - distance <= v && center + distance >= v;
}

template <class A, class B>
inline bool IsNear_l116de0(const A& a, const B& b, f32 distance) {
    return IsNear_l116de0(a.x, b.x, distance) && IsNear_l116de0(a.y, b.y, distance);
}

template <class B>
inline f32 DistSq_l116de0(const UnkVec2_l116de0& a, const B& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

template <class B>
inline f32 Dot_l116de0(const UnkVec2_l116de0& a, const B& b) {
    return a.x * b.x + a.y * b.y;
}

// The unit direction from `a` to `b`, or zero when they coincide.
template <class V>
inline V Direction_l116de0(const UnkVec2_l116de0& a, const UnkVec2_l116de0& b) {
    V d{b.x - a.x, b.y - a.y};
    f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        d.x *= inverse;
        d.y *= inverse;
    }
    return d;
}

// Grows the box around the vertices again (fn_7100119b88's work, inlined).
static inline void UpdateBox(UnkPolygon2D* self) {
    self->box_min.x = 3.4028235e+38f;
    self->box_min.y = 3.4028235e+38f;
    self->box_max.x = -3.4028235e+38f;
    self->box_max.y = -3.4028235e+38f;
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

// Whether the ray through the middle of the first edge meets the nearest edge from behind, or the point is on an edge.
static inline bool IsBehindNearestEdge(const UnkPolygon2D* polygon, const CVector2D* point, f32 scale) {
    const UnkVec2_l116de0 second = polygon->vertices[1].pos;
    const UnkVec2_l116de0 first = polygon->vertices[0].pos;
    const UnkVec2_l116de0 middle = first + (second - first) * 0.5f;
    const UnkVec2_l116de0 origin = *point;
    const UnkVec2_l116de0 way = (middle - origin) * 1.1f;
    const UnkVec2_l116de0 far_end = origin + way;
    UnkSegment2D ray(*point, CVector2D{far_end.x, far_end.y});

    UnkSegment2D met;
    met.start.x = 0.0f;
    met.start.y = 0.0f;
    met.end.x = 0.0f;
    met.end.y = 0.0f;
    met.field_0x10 = -1.0f;
    UnkVec2_l116de0 met_point(0.0f, 0.0f);
    f32 met_distance = -1.0f;
    bool met_front = true;
    const f32 tolerance = scale * scale;
    for (u32 i = polygon_edges::EdgeCount(polygon); i > 0; --i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(polygon, i - 1);
        const UnkVec2_l116de0 start = edge.start;
        const UnkVec2_l116de0 end = edge.end;
        if (IsNear_l116de0(*point, start, 0.001f) || IsNear_l116de0(*point, end, 0.001f))
            return true;
        f32 outline =
            fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&edge), point, nullptr, nullptr);
        if (outline - tolerance <= 0.0f && outline + tolerance >= 0.0f)
            return true;

        f32 s = 0.0f;
        f32 t = 0.0f;
        f32 u = 0.0f;
        CVector2D crossing = {0.0f, 0.0f};
        CVector2D other = {0.0f, 0.0f};
        fn_7100126550(&ray, &edge, &s, &t, &u, &crossing, &other);
        if (!IsNear_l116de0(s, 0.0f, 1.0f))
            continue;
        const UnkVec2_l116de0 hit = crossing;

        // At a corner the edge counts only when the ray runs against its normal.
        bool front = true;
        if (IsNear_l116de0(hit, start, 0.001f) || IsNear_l116de0(hit, end, 0.001f)) {
            UnkVec2Result normal = fn_7100125e78(&edge);
            front = !(way.x * normal.x + way.y * normal.y > 0.0f);
        }
        if (met_distance < 0.0f) {
            fn_7100125b44(&met, &edge);
            met_distance = DistSq_l116de0(hit, *point);
            met_point = hit;
            met_front = front;
        } else {
            f32 distance = DistSq_l116de0(hit, *point);
            bool same = IsNear_l116de0(hit, met_point, 0.1f);
            bool settled;
            if (same) {
                // Both edges meet at the corner: the one that turns back more is the nearer.
                CVector2D along = {0.0f, 0.0f};
                UnkVec2_l116de0 met_along(0.0f, 0.0f);
                const bool follows = IsNear_l116de0(edge.start, met.end, 0.001f);
                const UnkVec2_l116de0 met_start = met.start;
                const UnkVec2_l116de0 met_end = met.end;
                if (follows) {
                    along = Direction_l116de0<CVector2D>(start, end);
                    met_along = Direction_l116de0<UnkVec2_l116de0>(met_end, met_start);
                } else {
                    along = Direction_l116de0<CVector2D>(end, start);
                    met_along = Direction_l116de0<UnkVec2_l116de0>(met_start, met_end);
                }
                if (!(Dot_l116de0(way, along) < Dot_l116de0(way, met_along)))
                    continue;
                if (met_front)
                    front = true;
                settled = front;
            } else {
                if (!(distance < met_distance))
                    continue;
                if (met_front)
                    front = true;
                settled = met_front;
            }
            // A front edge stays in front; one that turns away counts only when it is met somewhere else.
            if (!settled && !(DistSq_l116de0(hit, met_point) > 0.1f))
                front = false;
            fn_7100125b44(&met, &edge);
            met_distance = distance;
            met_point = hit;
            met_front = front;
        }
    }
    if (!met_front)
        return false;
    if (IsNear_l116de0(met_distance, 0.0f, tolerance))
        return true;
    if (met_distance > 0.0f) {
        UnkVec2Result normal = fn_7100125e78(&met);
        if (way.x * normal.x + way.y * normal.y < 0.0f)
            return true;
    }
    return false;
}

// `a` picks the count of crossings, `b` the check against the polygon's box first.
bool fn_7100116de0(UnkEntry* entry, void* arg, bool a, bool b, f32 scale) {
    auto* polygon = reinterpret_cast<UnkPolygon2D*>(entry);
    auto* point = static_cast<const CVector2D*>(arg);
    if (!polygon->closed)
        return false;
    if (polygon->box_dirty)
        UpdateBox(polygon);
    const UnkVec2_l116de0 hi = polygon->box_max;
    const UnkVec2_l116de0 lo = polygon->box_min;
    if (b && (IsOutside_l116de0(hi.x + scale, point->x, lo.x - scale) ||
              IsOutside_l116de0(hi.y + scale, point->y, lo.y - scale)))
        return false;
    if (a) {
        if (polygon->count < 3)
            return false;
        const UnkPolygonVertex* v = polygon->vertices;
        bool inside = false;
        f32 x = point->x;
        f32 y = point->y;
        for (u32 i = 0, j = polygon->count - 1; i < polygon->count; j = i++) {
            const CVector2D& p = v[i].pos;
            const CVector2D& q = v[j].pos;
            if ((p.y <= y && y < q.y) || (q.y <= y && y < p.y)) {
                const f32 across = x - p.x;
                const f32 width = q.x - p.x;
                if (across < (y - p.y) * width / (q.y - p.y))
                    inside = !inside;
            }
        }
        return inside;
    }

    return polygon->count >= 2 && IsBehindNearestEdge(polygon, point, scale);
}
