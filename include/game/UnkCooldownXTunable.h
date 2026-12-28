#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The Cooldown X boss's tunables as its update reads them: a value range per phase and the time to cross it.
// Names and layouts are placeholders.
struct UnkCooldownXRange_l4d20a8 {
    f32 low;
    f32 high;
};

struct UnkCooldownXTunable_l4d20a8 {
    u8 pad_0x0[0x30];
    UnkCooldownXRange_l4d20a8 phases[4];  // 0x30
    f32 duration;                         // 0x50
};

extern UnkCooldownXTunable_l4d20a8 g_tunable_char_class_cooldown_x_boss_ai_component;
