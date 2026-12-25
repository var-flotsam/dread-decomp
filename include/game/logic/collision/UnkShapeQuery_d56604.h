#pragma once

// The types the shape queries of unit 2509 (tools/tu_map.py) pass around: the result bits a query returns in
// memory, the shared "nothing found" result, a 3D point and the 3x4 transform that places a shape. Used by the
// dispatch (src/game_hi/fn_7100d56604.cpp) and the type-specific queries it calls.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A query's result: bit 0 a hit, bit 1 stop. Returned in memory: its copy is user-written.
struct UnkFlags_d56604 {
    u32 bits;
    UnkFlags_d56604() : bits(0) {}
    UnkFlags_d56604(const UnkFlags_d56604& o) : bits(o.bits) {}
    UnkFlags_d56604& operator=(const UnkFlags_d56604& o) {
        bits = o.bits;
        return *this;
    }
};

// The "nothing found" result, shared by the unit's queries.
inline const UnkFlags_d56604& NoFlags_d56604() {
    static UnkFlags_d56604 s;
    return s;
}

struct Vec3_d56604 {
    f32 x, y, z;
    Vec3_d56604(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
    Vec3_d56604(const Vec3_d56604& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkMtx34 {
    f32 m[12];
    Vec3_d56604 GetTranslation() const { return Vec3_d56604{m[3], m[7], m[11]}; }
};

struct UnkWorld;
struct UnkShape_7100d56604;
struct UnkShape10;
struct UnkQueryBox;
struct UnkLocalQuery;
struct UnkColliderResult;

// The dispatch by the shape's type (src/game_hi/fn_7100d56604.cpp).
UnkFlags_d56604 fn_7100d56604(UnkWorld* self, const UnkQueryBox* box, UnkShape_7100d56604* shape,
                              const UnkMtx34* xf, void* arg, u32 arg2);
// The polygon collection shape's query (src/game/logic/collision/CPolygonCollectionShape.cpp).
UnkColliderResult fn_7100d65b70(UnkShape10* self, const UnkQueryBox* box, UnkLocalQuery* query);
