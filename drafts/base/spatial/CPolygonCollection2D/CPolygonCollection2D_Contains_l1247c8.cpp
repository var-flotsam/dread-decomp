// CPolygonCollection2D: whether a point lies in the collection's closed polygons. A ray from the point towards (1, 1)
// is cut with every edge; which way the edge of the nearest crossing faces decides. A point on a corner is inside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkTU108.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygonList_d52fcc;

struct UnkPolygonList_l1247c8 {
    UnkPolygon2D* polygons;
    u32 count;
};

typedef u32 __attribute__((may_alias)) UnkWord_l1247c8;

// A point that copies itself word by word, as base::math::Vector3 does.
struct UnkPoint2_l1247c8 {
    f32 x;
    f32 y;

    UnkPoint2_l1247c8() {}
    UnkPoint2_l1247c8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint2_l1247c8(const UnkPoint2_l1247c8& o) {
        reinterpret_cast<UnkWord_l1247c8*>(this)[0] = reinterpret_cast<const UnkWord_l1247c8*>(&o)[0];
        reinterpret_cast<UnkWord_l1247c8*>(this)[1] = reinterpret_cast<const UnkWord_l1247c8*>(&o)[1];
    }

    void Set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    const CVector2D& Vector() const { return *reinterpret_cast<const CVector2D*>(this); }
};

// A segment (base/math/UnkSegment2D.h) by its points; a copy forgets the length.
struct UnkSegmentPoints_l1247c8 {
    UnkPoint2_l1247c8 start;
    UnkPoint2_l1247c8 end;
    f32 length;

    UnkSegmentPoints_l1247c8() : start(0.0f, 0.0f), end(0.0f, 0.0f), length(-1.0f) {}
    UnkSegmentPoints_l1247c8(const UnkSegmentPoints_l1247c8& o) : start(o.start), end(o.end), length(-1.0f) {}

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(this); }
};
static_assert(sizeof(UnkSegmentPoints_l1247c8) == sizeof(UnkSegment2D), "layout");

// The ray's direction in x and in y.
static const f32 kRay = 0.70710677f;

inline u32 EdgeCount_l1247c8(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

inline bool IsNearWithin_l1247c8(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline bool IsNearPoint_l1247c8(const UnkPoint2_l1247c8& a, const UnkPoint2_l1247c8& b) {
    return IsNearWithin_l1247c8(a.x, b.x, 0.001f) && IsNearWithin_l1247c8(a.y, b.y, 0.001f);
}

inline bool IsOutside_l1247c8(f32 v, f32 hi, f32 lo) {
    return v > hi || v < lo;
}

inline f32 DistanceSq_l1247c8(const UnkPoint2_l1247c8& a, const UnkPoint2_l1247c8& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

inline void Normalize_l1247c8(f32& x, f32& y) {
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        x *= inverse;
        y *= inverse;
    }
}

// How far a direction goes along the ray.
inline f32 AlongRay_l1247c8(const UnkVec2Result& v) {
    return v.x * kRay + v.y * kRay;
}

// Which way a crossing as near as the last one counts: as the last one if that faced away.
inline void SettleTie_l1247c8(bool& facing, const bool& away, const UnkPoint2_l1247c8& hit,
                              const UnkPoint2_l1247c8& last) {
    if (away)
        facing = true;
    else if (!facing && !(DistanceSq_l1247c8(hit, last) > 0.1f))
        facing = false;
}

bool fn_71001247c8(const UnkPolygonList_d52fcc* list_, const UnkPoint2D_d52bd0* point_) {
    auto* list = reinterpret_cast<const UnkPolygonList_l1247c8*>(list_);
    auto* point = reinterpret_cast<const UnkPoint2_l1247c8*>(point_);
    const UnkSegment2D ray(point->Vector(), UnkPoint2_l1247c8(point->x + 100000.0f, point->y + 100000.0f).Vector());
    UnkSegmentPoints_l1247c8 best;
    f32 best_distance = -1.0f;

    for (u32 n = list->count; n != 0; --n) {
        UnkPolygon2D* polygon = &list->polygons[n - 1];
        if (!polygon->closed)
            continue;
        if (polygon->box_dirty)
            fn_7100119b88(polygon);
        if (IsOutside_l1247c8(point->x, polygon->box_max.x + 0.1f, polygon->box_min.x - 0.1f))
            continue;
        if (IsOutside_l1247c8(point->y, polygon->box_max.y + 0.1f, polygon->box_min.y - 0.1f))
            continue;

        // The polygon's crossings count only if the nearest of them faces away.
        UnkSegmentPoints_l1247c8 saved(best);
        const f32 saved_distance = best_distance;
        bool away = true;
        UnkPoint2_l1247c8 last(0.0f, 0.0f);
        for (u32 i = EdgeCount_l1247c8(polygon); i != 0; --i) {
            const UnkPolygonVertex* v = polygon->vertices;
            const UnkSegment2D segment(v[i - 1].pos, (i == polygon->count ? v : &v[i])->pos);
            const UnkPoint2_l1247c8 start(reinterpret_cast<const UnkSegmentPoints_l1247c8&>(segment).start);
            const UnkPoint2_l1247c8 end(reinterpret_cast<const UnkSegmentPoints_l1247c8&>(segment).end);
            if (IsNearPoint_l1247c8(*point, start) || IsNearPoint_l1247c8(*point, end))
                return true;
            UnkContact2D contact = {};
            if (!fn_710012be70(&ray, &segment, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
                continue;
            UnkPoint2_l1247c8 hit;
            fn_710007b430(reinterpret_cast<CVector2D*>(&hit), &contact.point);
            bool facing = !(IsNearPoint_l1247c8(hit, start) || IsNearPoint_l1247c8(hit, end)) ||
                          !(AlongRay_l1247c8(fn_7100125e78(&segment)) > 0.0f);

            if (best_distance < 0.0f) {
                fn_7100125b44(best.Segment(), &segment);
                last.Set(hit.x, hit.y);
                best_distance = DistanceSq_l1247c8(hit, *point);
                away = facing;
                continue;
            }

            const f32 distance = DistanceSq_l1247c8(hit, *point);
            if (IsNearWithin_l1247c8(best_distance, distance, 0.1f)) {
                // As near as the best one: the edge turned further from the ray wins.
                const UnkPoint2_l1247c8 best_start(best.start);
                const UnkPoint2_l1247c8 best_end(best.end);
                f32 ax, ay, bx, by;
                if (IsNearPoint_l1247c8(start, best_end)) {
                    ax = end.x - start.x;
                    ay = end.y - start.y;
                    Normalize_l1247c8(ax, ay);
                    bx = best_start.x - best_end.x;
                    by = best_start.y - best_end.y;
                } else {
                    ax = start.x - end.x;
                    ay = start.y - end.y;
                    Normalize_l1247c8(ax, ay);
                    bx = best_end.x - best_start.x;
                    by = best_end.y - best_start.y;
                }
                Normalize_l1247c8(bx, by);
                const f32 along = AlongRay_l1247c8(UnkVec2Result(ax, ay));
                const f32 best_along = AlongRay_l1247c8(UnkVec2Result(bx, by));
                if (along < best_along)
                    SettleTie_l1247c8(facing, away, hit, last);
                else if (along == best_along && AlongRay_l1247c8(fn_7100125e78(best.Segment())) >= 0.0f)
                    SettleTie_l1247c8(facing, away, hit, last);
                else
                    continue;
            } else {
                if (!(distance < best_distance))
                    continue;
                if (away)
                    facing = true;
                else if (!(DistanceSq_l1247c8(hit, last) > 0.1f))
                    facing = false;
            }
            fn_7100125b44(best.Segment(), &segment);
            last.Set(hit.x, hit.y);
            best_distance = distance;
            away = facing;
        }
        if (!away) {
            fn_7100125b44(best.Segment(), saved.Segment());
            best_distance = saved_distance;
        }
    }
    if (!(best_distance < 0.0f) && AlongRay_l1247c8(fn_7100125e78(best.Segment())) < 0.0f)
        return true;
    return false;
}
