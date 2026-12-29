#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "game/UnkPlasmaHitObject_l6b5c00.h"
#include "game/UnkPlasmaRef_l6b5c00.h"
#include "game/UnkPlasmaVec_l6b5c00.h"
#include "types.h"

struct UnkPlasmaHit_l6b5c00 {
    UnkPlasmaRef_l6b5c00<UnkPlasmaHitObject_l6b5c00> object;
    UnkPlasmaRef_l6b5c00<base::RefCounted> field_0x8;
    s32 id;
    UnkPlasmaVec_l6b5c00 point;
    UnkPlasmaVec_l6b5c00 field_0x20;
    UnkPlasmaVec_l6b5c00 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkPlasmaHit_l6b5c00() : id(-1), fraction(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkPlasmaHit_l6b5c00) == 0x48, "UnkPlasmaHit_l6b5c00 layout");
