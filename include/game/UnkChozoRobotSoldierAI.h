#pragma once

// CChozoRobotSoldierAIComponent as its side and target checks read it (units 2702 and 811, and its own).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkAISettings_l10f3cc {
    u8 pad_0x0[0x48a];
    u8 field_0x48a;  // set: the blocked sides always apply
};

struct UnkAIState_l10f3cc {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
    u8 field_0x3;
};

// The AI component, with the members its checks read.
struct UnkChozoRobotSoldierAI_b66a2 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x15d8];
    UnkAISettings_l10f3cc* settings;  // 0x1610
    u8 pad_0x1618[0x13090];

    UnkAIState_l10f3cc state;  // 0x146a8
    u8 pad_0x146ac[0x27768 - 0x146ac];
    u16* ids;      // 0x27768
    u32 id_count;  // 0x27770
};
static_assert(__builtin_offsetof(UnkChozoRobotSoldierAI_b66a2, state) == 0x146a8, "layout");
