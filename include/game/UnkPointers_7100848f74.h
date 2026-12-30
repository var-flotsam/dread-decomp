#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshHit.h"
#include "types.h"

struct UnkBeamLeg_l848f74;
struct UnkBeamTarget_l848f74;

// What fn_7100848f74 takes first (0x38 bytes).
struct UnkPointers_7100848f74 {
    const bool* field_0x0;
    base::global::CRntVector<UnkBeamLeg_l848f74>* field_0x8;
    f32* field_0x10;
    const UnkNavMeshHit* field_0x18;
    base::math::CVector2D* field_0x20;
    UnkBeamTarget_l848f74* field_0x28;
    s32* field_0x30;
};
