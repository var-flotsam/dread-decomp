#pragma once

// A 2D polygon of unit 1442, open or closed, and its edge walk.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkPolygonVertex_l96e728 {
    base::math::CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D_l96e728 {
    UnkPolygonVertex_l96e728* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }
    // Edge `i`: from its vertex to the next one, wrapping to the first.
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].pos, (i == count - 1 ? vertices : &vertices[i + 1])->pos);
    }
};

// The edge next to edge `i`: the following one when `forward`, else the previous one.
UnkSegment2D fn_710096e728(const UnkPolygon2D_l96e728* polygon, u32 i, bool forward);
