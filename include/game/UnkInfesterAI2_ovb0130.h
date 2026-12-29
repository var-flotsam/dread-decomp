#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBlackboard.h"
#include "types.h"

struct UnkInfesterOwner2_ovb0130 {
    u8 pad_0x0[0x2c8];
    void* field_0x2c8;
};

struct UnkInfesterAI2_ovb0130 {
    u8 pad_0x0[0x30];
    UnkInfesterOwner2_ovb0130* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1260[0x146d4 - 0x1260 - sizeof(CBlackboard)];
    f32 combat_time;  // 0x146d4
    f32 timer;        // 0x146d8
    bool field_0x146dc;
};
static_assert(__builtin_offsetof(UnkInfesterAI2_ovb0130, combat_time) == 0x146d4, "layout");
