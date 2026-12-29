#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitRef_l632aac.h"
#include "game/UnkHitVec_l632aac.h"
#include "types.h"

struct UnkHit_l632aac {
    UnkHitRef_l632aac object;
    UnkHitRef_l632aac field_0x8;
    s32 id;
    UnkHitVec_l632aac point;
    UnkHitVec_l632aac field_0x20;
    UnkHitVec_l632aac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l632aac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l632aac& operator=(const UnkHit_l632aac& o) {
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
static_assert(sizeof(UnkHit_l632aac) == 0x48, "UnkHit_l632aac layout");
