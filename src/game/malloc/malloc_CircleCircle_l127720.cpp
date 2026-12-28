// Unit 110 (2D geometry): two circles against each other. Coincident circles of one radius, and with
// `inside` one circle holding the other's centre, give one contact at a centre; touching circles give
// one contact and crossing circles two, each with the normals towards both centres.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU107.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// Up to N contact points, built in place.
template <u32 N>
struct UnkContactList_l127720 {
    u32 count;
    u8 storage[N * sizeof(UnkContact2D)];

    UnkContact2D* Begin() { return reinterpret_cast<UnkContact2D*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContact2D& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkContact2D)], 0, (u64)(size - count) * sizeof(UnkContact2D));
            count = size;
        }
        return Begin()[index];
    }

    // The first point, counted and zeroed when there is none.
    UnkContact2D& First() {
        if (count == 0) {
            Begin()[0] = UnkContact2D{};
            count = 1;
        }
        return Begin()[0];
    }
};

static inline const CVector2D& Centre_7100127720(const UnkCircle2D* circle) {
    return reinterpret_cast<const CVector2D&>(*circle);
}

static inline UnkContact2D MakeContact_7100127720(const CVector2D& point, const CVector2D& normal_a, const CVector2D& normal_b) {
    UnkContact2D contact = {};
    contact.SetPoint(point.x, point.y);
    contact.SetNormalA(normal_a);
    contact.SetNormalB(normal_b);
    return contact;
}

// The contact of two circles at one centre: the normals go up and down.
static inline UnkContact2D MakeCentreContact_7100127720(const UnkCircle2D* circle) {
    const CVector2D up = {0.0f, 1.0f};
    return MakeContact_7100127720(Centre_7100127720(circle), up, CVector2D{-up.x, -up.y});
}

// The unit vector from the circle's centre to the point (zero at the centre).
static inline CVector2D DirectionFrom_7100127720(const UnkCircle2D* circle, const CVector2D& point) {
    CVector2D direction = point - Centre_7100127720(circle);
    Normalize(direction);
    return direction;
}

// The same with the centre copied first.
static inline CVector2D DirectionFromCopy_7100127720(const UnkCircle2D* circle, const CVector2D& point) {
    const CVector2D centre = Centre_7100127720(circle);
    CVector2D direction = point - centre;
    Normalize(direction);
    return direction;
}

// Whether the circle holds the other's centre.
static inline bool HoldsCentre_7100127720(const UnkCircle2D* circle, const UnkCircle2D* other) {
    return fn_710010f838(circle, reinterpret_cast<const UnkCapsule2D*>(other), 0.0f);
}

bool fn_7100127720(const UnkCircle2D* a, const UnkCircle2D& b, UnkContactBuffer<2>* out, bool inside) {
    UnkContactList_l127720<2>* contacts = reinterpret_cast<UnkContactList_l127720<2>*>(out);
    f32 ra = a->radius;
    f32 rb = b.radius;
    const CVector2D between = Centre_7100127720(&b) - Centre_7100127720(a);
    f32 dist = Length(between);
    if (ra == rb && dist == 0.0f) {
        contacts->First() = MakeCentreContact_7100127720(a);
        return true;
    }
    f32 sum = ra + rb;
    if (dist > sum)
        return false;
    if (dist < fabsf(ra - rb)) {
        if (inside) {
            if (HoldsCentre_7100127720(&b, a))
                contacts->First() = MakeCentreContact_7100127720(a);
            else if (HoldsCentre_7100127720(a, &b))
                contacts->First() = MakeCentreContact_7100127720(&b);
        }
        return contacts->count != 0;
    }

    // The chord through the crossing points: its distance from a's centre and its half length.
    const CVector2D normal{between.x / dist, between.y / dist};
    f32 along = (ra * ra - rb * rb + dist * dist) / (2.0f * dist);
    f32 half = sqrtf(ra * ra - along * along);
    const CVector2D middle = normal * along + Centre_7100127720(a);
    if (dist == sum) {
        contacts->At(contacts->count) = MakeContact_7100127720(middle, normal, CVector2D{-normal.x, -normal.y});
        return true;
    }

    const CVector2D offset = normal * half;
    const CVector2D first{offset.y + middle.x, middle.y - offset.x};
    const CVector2D first_a = DirectionFromCopy_7100127720(a, first);
    const CVector2D first_b = DirectionFrom_7100127720(&b, first);
    contacts->At(contacts->count) = MakeContact_7100127720(first, first_a, first_b);
    const CVector2D second{middle.x - offset.y, offset.x + middle.y};
    const CVector2D second_a = DirectionFrom_7100127720(a, second);
    const CVector2D second_b = DirectionFrom_7100127720(&b, second);
    contacts->At(contacts->count) = MakeContact_7100127720(second, second_a, second_b);
    return true;
}
