#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitVec_l64b884.h"
#include "types.h"

// A collision hit without the two references UnkCollisionHit_l64b884 starts with and without its last word.
struct UnkHitWithoutRefs {
    s32 id;
    UnkHitVec_l64b884 point;
    UnkHitVec_l64b884 field_0x10;
    UnkHitVec_l64b884 normal;
    u32 field_0x28;
    u32 flags;

    UnkHitWithoutRefs()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};
static_assert(sizeof(UnkHitWithoutRefs) == 0x30, "UnkHitWithoutRefs layout");
