#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitOwner_l9ee384.h"
#include "game/UnkHitRef_l9ee384.h"
#include "game/UnkHitVec_l9ee384.h"
#include "types.h"

// A collision hit (0x48 bytes): the object hit and a second reference, a word that starts at -1,
// the point, two vectors and three words.
struct UnkHit_l9ee384 {
    UnkHitRef_l9ee384 object;
    UnkHitRef_l9ee384 field_0x8;
    s32 field_0x10;
    UnkHitVec_l9ee384 point;
    UnkHitVec_l9ee384 field_0x20;
    UnkHitVec_l9ee384 normal;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkHit_l9ee384()
        : field_0x10(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f),
          field_0x38(0), field_0x3c(0), field_0x40(0) {}
    UnkHit_l9ee384& operator=(const UnkHit_l9ee384& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        field_0x10 = o.field_0x10;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        field_0x3c = o.field_0x3c;
        field_0x40 = o.field_0x40;
        return *this;
    }

    // Whether the object hit is of one of the two kinds that fn_71009ee384 probes again from.
    bool IsProbedAgain() const {
        if (!object.ptr || !object.ptr->owner)
            return false;
        u64 hash = object.ptr->owner->kind->hash;
        return hash == 0x02906979c2f19539 || hash == 0xfb8851303c4b6176;
    }
};
static_assert(sizeof(UnkHit_l9ee384) == 0x48, "UnkHit_l9ee384 layout");
