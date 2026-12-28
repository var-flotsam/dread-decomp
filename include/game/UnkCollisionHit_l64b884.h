#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitRef_l64b884.h"
#include "game/UnkHitVec_l64b884.h"
#include "types.h"

struct UnkCollisionHit_l64b884 {
    UnkHitRef_l64b884 object;
    UnkHitRef_l64b884 field_0x8;
    s32 id;
    UnkHitVec_l64b884 point;
    UnkHitVec_l64b884 field_0x20;
    UnkHitVec_l64b884 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l64b884()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
