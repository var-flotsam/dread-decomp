#pragma once

// The shape of a navmesh::CFixedDynamicSmartLinkRule.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// A 2D direction or point, copied word by word as base::math::Vector3 is.
struct UnkPoint_l26f790 {
    f32 x;
    f32 y;
    UnkPoint_l26f790(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l26f790(const UnkPoint_l26f790& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }
    UnkPoint_l26f790 operator-() const { return UnkPoint_l26f790(-x, -y); }
};

// The shape of the rule: the vector it starts along, the one it ends along, and its parts.
// What the sides have to be like, by `cell_kind`: 1 closed, 2 open, 3 closed or open in long runs, 4 as 3 but
// starting with a closed run, 5 closed and blocked, 6 facing `second` whether open or not. 1, 2, 3 and 4 too face
// `second` where they are closed.
struct UnkShape_l26f790 {
    UnkPoint_l26f790 first;      // 0x0
    UnkPoint_l26f790 second;     // 0x8
    UnkShape_l26f790* children;  // 0x10
    u32 child_count;             // 0x18
    u8 pad_0x1c[0x1c];
    bool leaf;        // 0x38
    f32 length;       // 0x3c
    u32 cell_kind;    // 0x40
    u32 stop;         // 0x44, 1: at `length` or later, 2: at `length` exactly
    f32 limit;        // 0x48
    bool list_sides;  // 0x4c
};
static_assert(sizeof(UnkShape_l26f790) == 0x50, "UnkShape_l26f790 layout");
