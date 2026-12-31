#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitRefA_ovb0198u.h"
#include "game/UnkHitRefB_ovb0198u.h"
#include "game/UnkHitVec_ovb0198u.h"
#include "types.h"

struct UnkCollisionHit_ovb0198u {
    UnkHitRefA_ovb0198u object;
    UnkHitRefB_ovb0198u field_0x8;
    s32 id;
    UnkHitVec_ovb0198u point;
    UnkHitVec_ovb0198u field_0x20;
    UnkHitVec_ovb0198u normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_ovb0198u()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    struct Reversed {};
    UnkCollisionHit_ovb0198u(const UnkCollisionHit_ovb0198u& o, Reversed) : object(o.object), field_0x8(o.field_0x8) {
        const s32 new_id = o.id;
        const UnkHitVec_ovb0198u new_point = o.point;
        const UnkHitVec_ovb0198u new_normal = o.normal;
        const u32 new_field_0x38 = o.field_0x38;
        const u32 new_flags = o.flags;
        const u32 new_field_0x40 = o.field_0x40;
        const UnkHitVec_ovb0198u reversed(-new_normal.x, -new_normal.y, -new_normal.z);
        id = new_flags & 1 ? new_id : -1;
        point = new_point;
        field_0x20 = reversed;
        normal = new_normal;
        flags = new_flags | 0x21;
        field_0x40 = new_field_0x40;
        field_0x38 = new_field_0x38;
    }
    UnkCollisionHit_ovb0198u& operator=(const UnkCollisionHit_ovb0198u& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkCollisionHit_ovb0198u) == 0x48, "UnkCollisionHit_ovb0198u layout");
