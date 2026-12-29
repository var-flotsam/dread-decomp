#pragma once

// CBehaviorTreeAIComponent with its attack settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkAttackSettings_l369db8 {
    u8 pad_0x0[0x140];
    bool use_distance;  // 0x140
    u8 pad_0x141[0x3bb];
    bool enabled;  // 0x4fc
    bool field_0x4fd;
};

struct UnkBTAIComponent_l369db8 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x1130];
    u8 params[8];  // 0x1168, the attack parameters
    u8 pad_0x1170[0x13548];
    UnkAttackSettings_l369db8* settings;  // 0x146b8
};
static_assert(__builtin_offsetof(UnkBTAIComponent_l369db8, settings) == 0x146b8, "settings");
