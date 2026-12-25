// Unit 110 (2D geometry): a segment against an upright capsule: its lower and upper end circles, then its left
// and right sides, up to two contact points at different heights; with `inside`, a segment that starts in the
// capsule and crosses nothing gives its middle.
#include <float.h>
#include <math.h>
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "engine/UnkCapsule2D.h"
#include "game/UnkCircle2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkShape8Geometry;

// A segment against a circle, and whether a point lies inside a capsule.
// The first is in the original's unit, where the compiler sees that it keeps no pointer to `out`; noescape says so here.
bool fn_71001271d0(const void* b, const UnkCircle2D* a, __attribute__((noescape)) UnkContactBuffer<2>* out, bool flag);
bool fn_710010f774(const UnkCapsule2D* capsule, const CVector2D* point);

// One contact point: the position, the normal of each shape and which of them are set.
struct UnkContactPoint_l129910 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkContactPoint_l129910& operator=(const UnkContactPoint_l129910& o) {
        point.x = o.point.x;
        point.y = o.point.y;
        point.z = o.point.z;
        normal_a.x = o.normal_a.x;
        normal_a.y = o.normal_a.y;
        normal_a.z = o.normal_a.z;
        normal_b.x = o.normal_b.x;
        normal_b.y = o.normal_b.y;
        normal_b.z = o.normal_b.z;
        param = o.param;
        flags = o.flags;
        return *this;
    }

    void SetPoint(const CVector3D& p) {
        point = p;
        flags |= 8;
    }
};

// Up to two contact points, built in place.
struct UnkContactList_l129910 {
    u32 count;
    u8 storage[2 * sizeof(UnkContactPoint_l129910)];

    UnkContactPoint_l129910* Begin() { return reinterpret_cast<UnkContactPoint_l129910*>(storage); }

    // The point at `index`; the points up to it are added, zeroed, when it lies past the count.
    UnkContactPoint_l129910& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            for (u32 i = count; i < size; ++i)
                new (&storage[i * sizeof(UnkContactPoint_l129910)]) UnkContactPoint_l129910{};
            count = size;
        }
        return Begin()[index];
    }
    void Add(const UnkContactPoint_l129910& point) {
        u32 size = count + 1;
        if (count < size) {
            for (u32 i = count; i < size; ++i)
                new (&storage[i * sizeof(UnkContactPoint_l129910)]) UnkContactPoint_l129910{};
            count = size;
        }
        Begin()[size - 1] = point;
    }
};

static inline CVector2D Vec(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

static inline UnkCircle2D Circle(f32 x, f32 y, f32 radius) {
    UnkCircle2D c;
    c.x = x;
    c.y = y;
    c.radius = radius;
    return c;
}

// The capsule's end circles and sides.
static inline UnkCircle2D LowerCircle(const UnkCapsule2D* capsule) {
    return Circle(capsule->center.x, capsule->center.y - capsule->half_height, capsule->radius);
}

static inline UnkCircle2D UpperCircle(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    return Circle(capsule->center.x + 0.0f, half_height + capsule->center.y, capsule->radius);
}

static inline UnkSegment2D LeftSide(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    f32 radius = capsule->radius;
    f32 x = capsule->center.x - radius;
    f32 y = capsule->center.y;
    return UnkSegment2D(Vec(x, y - half_height), Vec(0.0f + x, half_height + y));
}

static inline UnkSegment2D RightSide(const UnkCapsule2D* capsule) {
    f32 half_height = capsule->half_height;
    f32 radius = capsule->radius;
    f32 x = radius + capsule->center.x;
    f32 y = 0.0f + capsule->center.y;
    return UnkSegment2D(Vec(0.0f + x, half_height + y), Vec(x, y - half_height));
}

static inline bool CrossesCircle(const UnkSegment2D* segment, const UnkCircle2D& circle, UnkContactList_l129910* out) {
    return fn_71001271d0(segment, &circle, reinterpret_cast<UnkContactBuffer<2>*>(out), false);
}

static inline bool CrossesSide(const UnkSegment2D* segment, const UnkSegment2D& side, UnkContactPoint_l129910* out) {
    return fn_710012be70(segment, &side, reinterpret_cast<UnkContact_710012be70*>(out), false, 0.0f);
}

// CLEANUP(steering): noescape: the original's unit defines fn_71001271d0 and sees that it keeps no pointer to the list.
bool fn_7100129910(const void* b, const UnkShape8Geometry* a, UnkContactBuffer<4>* out, bool inside) {
    const UnkSegment2D* segment = static_cast<const UnkSegment2D*>(b);
    const UnkCapsule2D* capsule = reinterpret_cast<const UnkCapsule2D*>(a);
    UnkContactList_l129910* contacts = reinterpret_cast<UnkContactList_l129910*>(out);
    UnkContactPoint_l129910 left = {};
    UnkContactList_l129910 lower;
    lower.count = 0;
    CrossesCircle(segment, LowerCircle(capsule), &lower);
    for (u32 i = 0; i < lower.count && contacts->count < 2; ++i) {
        if (lower.At(i).normal_b.y <= FLT_EPSILON &&
            (contacts->count == 0 || fabsf(contacts->Begin()->point.y - lower.At(i).point.y) > 0.001f))
            contacts->Add(lower.At(i));
    }
    if (contacts->count == 2)
        return true;

    UnkContactList_l129910 upper;
    upper.count = 0;
    CrossesCircle(segment, UpperCircle(capsule), &upper);
    for (u32 i = 0; i < upper.count && contacts->count < 2; ++i) {
        if (upper.At(i).normal_b.y >= -FLT_EPSILON &&
            (contacts->count == 0 || fabsf(contacts->Begin()->point.y - upper.At(i).point.y) > 0.001f))
            contacts->Add(upper.At(i));
    }
    if (contacts->count == 2)
        return true;

    UnkSegment2D left_side = LeftSide(capsule);
    if (CrossesSide(segment, left_side, &left)) {
        if (contacts->count == 0 ||
            (contacts->count == 1 && fabsf(contacts->Begin()->point.y - left.point.y) > 0.001f))
            contacts->Add(left);
    }
    if (contacts->count == 2)
        return true;

    UnkContactPoint_l129910 right = {};
    UnkSegment2D right_side = RightSide(capsule);
    if (CrossesSide(segment, right_side, &right)) {
        if (contacts->count == 0 ||
            (contacts->count == 1 && fabsf(contacts->Begin()->point.y - right.point.y) > 0.001f))
            contacts->Add(right);
    } else if (contacts->count == 0 && inside && fn_710010f774(capsule, &segment->start)) {
        contacts->At(0).SetPoint(CVector3D{(segment->start.x + segment->end.x) * 0.5f,
                                           (segment->start.y + segment->end.y) * 0.5f, 0.0f});
    }
    return contacts->count != 0;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
