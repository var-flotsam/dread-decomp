#pragma once

// What the hit queries of a breakable tile group (CBreakableTileGroup's unit, 2213 of tools/tu_map.py) work
// on: the group's tiles, the square a tile covers, the contact points of a shape pair test and the hits
// written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkWeakRefAt.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "types.h"

// The contact points a shape pair test writes: a count, then up to N points. Here a point's normals are the
// direction from where the query started and the side of the tile.
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

// The point at `index`, the points up to it zeroed and counted first when it lies past the count.
template <u32 N>
static inline UnkContactPoint& PointAt(UnkContactBuffer<N>& buf, u64 index) {
    if (buf.count <= index) {
        __builtin_memset(&buf.points[buf.count], 0,
                         (u64)((u32)index - buf.count) * sizeof(UnkContactPoint) + sizeof(UnkContactPoint));
        buf.count = index + 1;
    }
    return buf.points[index];
}

// One tile of the group.
struct UnkHitTile {
    u8 pad_0x0[0x28];
    UnkVec2Result pos;  // 0x28
    u8 pad_0x30[0x8];
    s32 state;  // 0x38, 2 when broken
    u8 pad_0x3c[0x6c];
};
static_assert(sizeof(UnkHitTile) == 0xa8, "UnkHitTile layout");

struct UnkHitTileGroup {
    u8 pad_0x0[0x18];
    base::math::CVector2D origin;  // 0x18
    f32 z;                         // 0x20
    u32 width;   // 0x24, in tiles
    u32 height;  // 0x28
    u8 pad_0x2c[0x14];
    u32 tile_count;     // 0x40
    UnkHitTile* tiles;  // 0x48
    u8 pad_0x50[0x7c];
    u32 field_0xcc;
    UnkWeakTarget* collider;  // 0xd0
};
static_assert(__builtin_offsetof(UnkHitTileGroup, collider) == 0xd0, "UnkHitTileGroup layout");

static inline UnkVec2Result operator+(const UnkVec2Result& a, const UnkVec2Result& b) {
    return UnkVec2Result(a.x + b.x, a.y + b.y);
}

static inline UnkVec2Result operator*(const UnkVec2Result& a, f32 s) {
    return UnkVec2Result(a.x * s, a.y * s);
}

// The square a tile covers.
struct UnkTileBox {
    UnkVec2Result min;
    UnkVec2Result max;

    UnkTileBox(const UnkVec2Result& lower, const UnkVec2Result& upper) : min(lower), max(upper) {}
};

// A contact point as it is reported, with the index of the tile.
struct UnkTileContactHit {
    s32 tile;
    base::math::CVector3D pos;
    base::math::CVector3D field_0x10;
    base::math::CVector3D field_0x1c;
    u32 field_0x28;
    u32 flags;

    UnkTileContactHit(s32 tile_, const UnkContactPoint& p)
        : tile(tile_), pos{p.point.x, p.point.y, p.point.z}, field_0x10{p.normal_a.x, p.normal_a.y, p.normal_a.z},
          field_0x1c{p.normal_b.x, p.normal_b.y, p.normal_b.z}, field_0x28(p.field_0x24), flags(p.flags | 1) {}
};

// One hit written out: the tile, the group's collider and the contact point.
struct UnkTileHitRecord {
    UnkHitTile* tile;
    UnkWeakRefAt<0> collider;  // 0x8
    u8 pad_0x10[0x8];
    UnkTileContactHit hit;  // 0x18
    u32 field_0x48;
    u8 pad_0x4c[0x4];
};
static_assert(sizeof(UnkTileHitRecord) == 0x50, "UnkTileHitRecord layout");
