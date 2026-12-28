#pragma once

// The graphics system (unit 259) as its draw passes see it: the draw objects and the two lists of instanced
// items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkCmd_l1cfe44;
struct UnkDrawObject_b0154;
struct UnkItem_l1cfe44;
struct UnkUniformTables;

struct UnkPassEntry_l1cfe44 {
    void* field_0x0;
    UnkCmd_l1cfe44* cmd;
    const base::math::Matrix44* matrices[0x180];
    u32 matrix_count;  // 0xc10
};

struct UnkPassList_l1cfe44 {
    UnkPassEntry_l1cfe44 entries[0x2000];
    u32 count;
};

struct UnkGfxJ_b0154 {
    u8 pad_0x0[0xb0130];
    u32 field_0xb0130;
    u8 pad_0xb0134[0xc0140 - 0xb0134];
    UnkDrawObject_b0154* objects[0x2000];  // 0xc0140
    u32 object_count;                      // 0xd0140
    u8 pad_0xd0144[0x118168 - 0xd0144];
    UnkPassList_l1cfe44 special_list;  // 0x118168
    UnkPassList_l1cfe44 list;          // 0x1948170
    u8 pad_0x3178178[0x317a998 - 0x3178178];
    u32 kind;  // 0x317a998
    u32 mode;  // 0x317a99c
    u8 pad_0x317a9a0[0x317ab28 - 0x317a9a0];
    const base::math::Matrix44* bound_matrix;  // 0x317ab28
    u8 pad_0x317ab30[0x317acb8 - 0x317ab30];
    UnkCmd_l1cfe44* field_0x317acb8;
    UnkItem_l1cfe44* bound_item;  // 0x317acc0
    u8 pad_0x317acc8[0x317ade8 - 0x317acc8];
    u64 matrix_location;  // 0x317ade8
    u8 pad_0x317adf0[0x317af68 - 0x317adf0];
    UnkUniformTables* uniforms;  // 0x317af68
    void* program;               // 0x317af70
    u8 pad_0x317af78[0x318366b - 0x317af78];
    bool bind_items;  // 0x318366b
};
static_assert(__builtin_offsetof(UnkGfxJ_b0154, list) == 0x1948170, "layout");
static_assert(__builtin_offsetof(UnkGfxJ_b0154, bound_item) == 0x317acc0, "layout");
static_assert(__builtin_offsetof(UnkGfxJ_b0154, bind_items) == 0x318366b, "layout");
