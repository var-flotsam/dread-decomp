#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkSabotoruUpdAI_A3_b75 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x146e8 - 0x1260 - sizeof(CBlackboard)];
    bool field_0x146e8;
};
