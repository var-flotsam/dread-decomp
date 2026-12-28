#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBallHitRef_l5cf2e8.h"
#include "game/UnkBallHitVec_l5cf2e8.h"
#include "types.h"

// A collision hit (0x48 bytes).
struct UnkBallHit_l5cf2e8 {
    UnkBallHitRef_l5cf2e8 object;
    UnkBallHitRef_l5cf2e8 field_0x8;
    s32 id;
    UnkBallHitVec_l5cf2e8 point;
    UnkBallHitVec_l5cf2e8 field_0x20;
    UnkBallHitVec_l5cf2e8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkBallHit_l5cf2e8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkBallHit_l5cf2e8) == 0x48, "UnkBallHit_l5cf2e8 layout");
