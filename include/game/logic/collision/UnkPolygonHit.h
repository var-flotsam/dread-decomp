#pragma once

// What a polygon collection shape's queries (src/game/logic/collision/CPolygonCollectionShape*) pass
// to their sink (UnkLocalQuery::vf_0x10) and collect from the pair tests.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkPolygon2D;

using base::math::CVector3D;

// The contact a pair test fills (as in src/game/UnkCollisionContacts.cpp): the point, the two
// shapes' normals and flags.
struct UnkContactPoint {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

// What the sink gets for a hit: the polygon, the edge's handle (the polygon's index in bits 16 to
// 30, the edge's in the low bits) and the contact.
struct UnkPolygonHit {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContactPoint point;
    UnkPolygonHit(const UnkPolygon2D* p, u32 h, UnkContactPoint c)
        : polygon(p),
          handle(h),
          point{{c.point.x, c.point.y, c.point.z},
                {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                c.field_0x24,
                c.flags} {}
};
static_assert(sizeof(UnkPolygonHit) == 0x38, "UnkPolygonHit layout");

// What the pair tests declare as their output; the queries here give them an UnkContactStorage.
template <u32 N>
struct UnkContactBuffer;

// Up to N points, built in place.
template <u32 N>
struct UnkContactStorage {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint)];
    UnkContactBuffer<N>* Out() { return reinterpret_cast<UnkContactBuffer<N>*>(this); }
    UnkContactPoint* begin() { return reinterpret_cast<UnkContactPoint*>(storage); }
    UnkContactPoint* end() { return begin() + count; }
    const UnkContactPoint* begin() const { return reinterpret_cast<const UnkContactPoint*>(storage); }
    const UnkContactPoint* end() const { return begin() + count; }
};
