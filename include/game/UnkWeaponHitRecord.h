#pragma once

// What a weapon's movement keeps of a hit in its damage request (+0x3b0): where and how it landed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What a hit test is told about the hit.
struct UnkWeaponHitInfo {
    u8 pad_0x0[0x14];
    f32 pos_x;  // 0x14
    f32 pos_y;
    f32 pos_z;
    f32 dir_x;
    f32 dir_y;
    f32 dir_z;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 extra;  // 0x38
};

struct UnkWeaponHitRecord {
    s32 id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 dir_x;
    f32 dir_y;
    f32 dir_z;
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
    f32 extra;
    s32 kind;

    // Takes over where and how the hit happened.
    void Set(const UnkWeaponHitInfo* info) {
        f32 px = info->pos_x;
        f32 py = info->pos_y;
        f32 pz = info->pos_z;
        f32 dx = info->dir_x;
        f32 dy = info->dir_y;
        f32 dz = info->dir_z;
        f32 v0 = info->field_0x2c;
        f32 v1 = info->field_0x30;
        f32 v2 = info->field_0x34;
        f32 v3 = info->extra;
        id = -1;
        pos_x = px;
        pos_y = py;
        pos_z = pz;
        dir_x = dx;
        dir_y = dy;
        dir_z = dz;
        field_0x1c = v0;
        field_0x20 = v1;
        field_0x24 = v2;
        extra = v3;
        kind = 0x238;
    }
};
