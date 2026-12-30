#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CBlackboard.h"
#include "types.h"

struct UnkSabotoruActor_A3_b75;

// CSabotoruAIComponent (reflected/CSabotoruAIComponent.h) as fn_71006798b8 and fn_71006799dc take it: its actor, its
// blackboard and the vector the former stores there as "vHomePos".
struct UnkSabotoruAI_A3_b75 {
    u8 pad_0x0[0x30];
    UnkSabotoruActor_A3_b75* actor;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14704 - 0x1260 - sizeof(CBlackboard)];
    base::math::CVector3D home;  // 0x14704
};
