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

void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2);

typedef u32 __attribute__((may_alias)) UnkWord_l116de0;

// A point that is copied word by word.
struct UnkPoint2_l116de0 {
    f32 x;
    f32 y;

    UnkPoint2_l116de0() {}
    UnkPoint2_l116de0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint2_l116de0(const UnkPoint2_l116de0& o) {
        reinterpret_cast<UnkWord_l116de0*>(this)[0] = reinterpret_cast<const UnkWord_l116de0*>(&o)[0];
        reinterpret_cast<UnkWord_l116de0*>(this)[1] = reinterpret_cast<const UnkWord_l116de0*>(&o)[1];
    }

    void Set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkPoint2_l116de0(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkPoint2_l116de0 operator+(const UnkPoint2_l116de0& o) const { return UnkPoint2_l116de0(x + o.x, y + o.y); }
    UnkPoint2_l116de0 operator-(const UnkPoint2_l116de0& o) const { return UnkPoint2_l116de0(x - o.x, y - o.y); }
    UnkPoint2_l116de0 operator*(f32 k) const { return UnkPoint2_l116de0(x * k, y * k); }
    UnkPoint2_l116de0& operator=(const UnkPoint2_l116de0& o) {
        reinterpret_cast<UnkWord_l116de0*>(this)[0] = reinterpret_cast<const UnkWord_l116de0*>(&o)[0];
        reinterpret_cast<UnkWord_l116de0*>(this)[1] = reinterpret_cast<const UnkWord_l116de0*>(&o)[1];
        return *this;
    }
    const CVector2D& Vector() const { return *reinterpret_cast<const CVector2D*>(this); }
};

// A segment (base/math/UnkSegment2D.h) by its points.
struct UnkSegmentPoints_l116de0 {
    UnkPoint2_l116de0 start;
    UnkPoint2_l116de0 end;
    f32 length;

    UnkSegmentPoints_l116de0() : start(0.0f, 0.0f), end(0.0f, 0.0f), length(-1.0f) {}

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(this); }
};
static_assert(sizeof(UnkSegmentPoints_l116de0) == sizeof(UnkSegment2D), "layout");

inline bool IsNearWithin_l116de0(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline bool IsNearPoint_l116de0(const UnkPoint2_l116de0& a, const UnkPoint2_l116de0& b, f32 tolerance) {
    return IsNearWithin_l116de0(a.x, b.x, tolerance) && IsNearWithin_l116de0(a.y, b.y, tolerance);
}

inline bool IsOutside_l116de0(f32 v, f32 hi, f32 lo) {
    return v > hi || v < lo;
}

inline f32 DistanceSq_l116de0(const UnkPoint2_l116de0& a, const UnkPoint2_l116de0& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// The unit vector from one point to another.
inline UnkPoint2_l116de0 Direction_l116de0(const UnkPoint2_l116de0& from, const UnkPoint2_l116de0& to) {
    UnkPoint2_l116de0 d(to.x - from.x, to.y - from.y);
    const f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        const f32 inverse = 1.0f / length;
        return UnkPoint2_l116de0(d.x * inverse, d.y * inverse);
    }
    return d;
}

template <class V>
inline f32 Dot_l116de0(const UnkPoint2_l116de0& a, const V& b) {
    return a.x * b.x + a.y * b.y;
}

// Whether the nearest crossing faces the point after a new one: as before, or, when the new one is settled or lies
// apart from the last one, as the new one does.
inline bool FacesAfter_l116de0(bool away, bool facing, bool settled, const UnkPoint2_l116de0& hit,
                               const UnkPoint2_l116de0& last) {
    bool result = away;
    if (!away && (settled || DistanceSq_l116de0(hit, last) > 0.1f))
        result = facing;
    return result;
}

// Makes a crossing the nearest one.
inline void Keep_l116de0(UnkSegmentPoints_l116de0& best, UnkPoint2_l116de0& last,
                         const UnkSegment2D& segment, const UnkPoint2_l116de0& hit) {
    fn_7100125b44(best.Segment(), &segment);
    last.Set(hit.x, hit.y);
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

// `a` picks the count of crossings, `b` the check against the polygon's box first.
bool fn_7100116de0(UnkEntry* entry, void* arg, bool a, bool b, f32 scale) {
    auto* polygon = reinterpret_cast<UnkPolygon2D*>(entry);
    auto* point = static_cast<const UnkPoint2_l116de0*>(arg);
    if (!polygon->closed)
        return false;
    if (polygon->box_dirty)
        UpdateBox(polygon);
    const CVector2D hi = polygon->box_max;
    const CVector2D lo = polygon->box_min;
    const f32 top = hi.y + scale;
    const f32 bottom = lo.y - scale;
    if (b && (IsOutside_l116de0(point->x, hi.x + scale, lo.x - scale) || IsOutside_l116de0(point->y, top, bottom)))
        return false;
    if (a) {
        if (polygon->count < 3)
            return false;
        bool inside = false;
        const f32 x = point->x;
        u32 last = polygon->count - 1;
        const UnkPolygonVertex* v = polygon->vertices;
        const f32 y = point->y;
        u32 i = 0;
        do {
            const CVector2D& p = v[i].pos;
            const CVector2D& q = v[last].pos;
            if ((p.y <= y && y < q.y) || (q.y <= y && y < p.y)) {
                const f32 across = x - p.x;
                const f32 width = q.x - p.x;
                if (across < (y - p.y) * width / (q.y - p.y))
                    inside = !inside;
            }
            last = i++;
        } while (i < polygon->count);
        return inside;
    }
    if (polygon->count >= 2) {
        // The ray runs from the point through the middle of the first edge.
        const UnkPoint2_l116de0 second = polygon->vertices[1].pos;
        const UnkPoint2_l116de0 first = polygon->vertices[0].pos;
        const UnkPoint2_l116de0 middle = first + (second - first) * 0.5f;
        const UnkPoint2_l116de0 origin = *point;
        const UnkPoint2_l116de0 way = (middle - origin) * 1.1f;
        const UnkSegment2D ray(point->Vector(), (origin + way).Vector());

        UnkPoint2_l116de0 last(0.0f, 0.0f);
        const f32 tolerance = scale * scale;
        UnkSegmentPoints_l116de0 best;
        bool faces = true;
        f32 best_distance = -1.0f;
        for (u32 i = polygon_edges::EdgeCount(polygon); i != 0; --i) {
            const UnkSegment2D segment = polygon_edges::EdgeAt(polygon, i - 1);
            const UnkPoint2_l116de0 start(reinterpret_cast<const UnkSegmentPoints_l116de0&>(segment).start);
            const UnkPoint2_l116de0 end(reinterpret_cast<const UnkSegmentPoints_l116de0&>(segment).end);
            if (IsNearPoint_l116de0(*point, start, 0.001f) || IsNearPoint_l116de0(*point, end, 0.001f))
                return true;
            const f32 outline = fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&segment),
                                              &point->Vector(), nullptr, nullptr);
            if (outline - tolerance <= 0.0f && outline + tolerance >= 0.0f)
                return true;

            f32 s = 0.0f;
            f32 t = 0.0f;
            f32 u = 0.0f;
            UnkPoint2_l116de0 crossing(0.0f, 0.0f);
            UnkPoint2_l116de0 other(0.0f, 0.0f);
            fn_7100126550(&ray, &segment, &s, &t, &u, reinterpret_cast<CVector2D*>(&crossing),
                          reinterpret_cast<CVector2D*>(&other));
            if (!IsNearWithin_l116de0(s, 0.0f, 1.0f))
                continue;
            const UnkPoint2_l116de0 hit(crossing);

            // At a corner the edge counts only when the ray runs against its normal.
            bool facing = true;
            if (IsNearPoint_l116de0(hit, start, 0.001f) || IsNearPoint_l116de0(hit, end, 0.001f))
                facing = !(Dot_l116de0(way, fn_7100125e78(&segment)) > 0.0f);

            if (best_distance < 0.0f) {
                fn_7100125b44(best.Segment(), &segment);
                best_distance = DistanceSq_l116de0(hit, *point);
                last.Set(hit.x, hit.y);
                faces = facing;
                continue;
            }

            const f32 distance = DistanceSq_l116de0(hit, *point);
            if (IsNearPoint_l116de0(hit, last, 0.1f)) {
                // Both edges meet at the corner: the one that turns back more is the nearer.
                const bool follows = IsNearPoint_l116de0(
                    reinterpret_cast<const UnkSegmentPoints_l116de0&>(segment).start, best.end, 0.001f);
                const UnkPoint2_l116de0 best_end(best.end);
                const UnkPoint2_l116de0 best_start(best.start);
                UnkPoint2_l116de0 toward;
                UnkPoint2_l116de0 best_toward;
                if (follows)
                    toward = Direction_l116de0(start, end);
                else
                    toward = Direction_l116de0(end, start);
                if (follows)
                    best_toward = Direction_l116de0(best_end, best_start);
                else
                    best_toward = Direction_l116de0(best_start, best_end);
                if (Dot_l116de0(way, toward) < Dot_l116de0(way, best_toward)) {
                    faces = FacesAfter_l116de0(faces, facing, facing, hit, last);
                    Keep_l116de0(best, last, segment, hit);
                    best_distance = distance;
                }
            } else if (distance < best_distance) {
                faces = FacesAfter_l116de0(faces, facing, false, hit, last);
                Keep_l116de0(best, last, segment, hit);
                best_distance = distance;
            }
        }
        if (faces) {
            if (IsNearWithin_l116de0(best_distance, 0.0f, tolerance))
                return true;
            if (best_distance > 0.0f) {
                const UnkVec2Result normal = fn_7100125e78(best.Segment());
                if (way.x * normal.x + way.y * normal.y < 0.0f)
                    return true;
            }
        }
    }
    return false;
}
