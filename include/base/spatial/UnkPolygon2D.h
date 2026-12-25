#pragma once

// A 2D polygon of 0x48 bytes (units 108 and 109 of tools/tu_map.py, next to
// base::spatial::CPolygonCollection2D) and the pool of them that handles address (bits 16 to 30 the
// polygon, the low 16 bits a vertex).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

// A polygon's vertex: its position and one more word.
struct UnkPolygonVertex {
    base::math::CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D {
    UnkPolygonVertex* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;                       // 0x2c
    bool box_dirty;                  // 0x2d: the box below is stale
    u8 unk_0x2e[0x2];
    base::math::CVector2D box_min;  // 0x30
    base::math::CVector2D box_max;  // 0x38
    u8 unk_0x40[0x8];

    // The edge from vertex i to the next one (the first after the last).
    __attribute__((always_inline)) UnkSegment2D Edge(u32 i) const {
        UnkPolygonVertex* v = vertices;
        const UnkPolygonVertex* next = count - 1 == i ? v : &v[i + 1];
        return UnkSegment2D(v[i].pos, next->pos);
    }
};
static_assert(sizeof(UnkPolygon2D) == 0x48, "UnkPolygon2D layout");

struct UnkPolygonCollection2D {
    UnkPolygon2D* polygons;
    u32 count;
    u8 unk_0xc[0x1c];
    base::math::CVector2D box_min;  // 0x28: the bounds of every polygon
    base::math::CVector2D box_max;  // 0x30
    bool box_dirty;                  // 0x38

    __attribute__((always_inline)) UnkPolygon2D* Find(u32 handle) {
        u32 index = (handle >> 16) & 0x7fff;
        if (index < count)
            return &polygons[index];
        return nullptr;
    }
};
