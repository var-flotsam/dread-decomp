#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPoint2D_d52bd0.h"
#include "types.h"

// One polygon of a collection (0x48 bytes).
struct UnkCollisionPolygon {
    const UnkPoint2D_d52bd0* points;
    u8 pad_0x8[0x20];
    f32 height;  // 0x28
    u8 field_0x2c;
    u8 pad_0x2d[0x1b];
};
static_assert(sizeof(UnkCollisionPolygon) == 0x48, "UnkCollisionPolygon layout");

// The polygons of a collection shape (its +0xa8).
struct UnkCollisionPolygonList {
    UnkCollisionPolygon* data;
    u32 count;

    UnkCollisionPolygon* begin() const { return data; }
    UnkCollisionPolygon* end() const { return data + count; }
};
