#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContact2D.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkHitQueryOf.h"
#include "types.h"

struct UnkPolygon2D;

// What a polygon collection's leaf test reports: the polygon, the leaf's handle and the contact.
struct UnkPolygonLeafHit {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContact2D point;

    // The contact is taken by value and stored word by word.
    UnkPolygonLeafHit(const UnkPolygon2D* p, u32 h, UnkContact2D c)
        : polygon(p), handle(h), point{{c.point.x, c.point.y, c.point.z},
                                       {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                                       {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                                       c.param,
                                       c.flags} {}
};
static_assert(sizeof(UnkPolygonLeafHit) == 0x38, "UnkPolygonLeafHit layout");
static_assert(sizeof(UnkHitQueryOf<UnkPolygonLeafHit>) == 0x28, "UnkHitQueryOf layout");

// The tree walk's visitor (UnkLeafVisitor<G, E>) as a leaf test that reports such a hit uses it.
template <class G, class E>
struct UnkPolygonLeafView {
    const G* shape;
    E extra;
    UnkHitQueryOf<UnkPolygonLeafHit>* query;
    UnkColliderResult result;
};
