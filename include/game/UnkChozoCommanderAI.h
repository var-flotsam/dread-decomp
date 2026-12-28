#pragma once

// CChozoCommanderAIComponent (tools/tu_map.py unit 665), as far as its functions use it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActor;

struct UnkCommanderAI_A2_b71 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x150d0 - 0x38];
    u8 field_0x150d0[8];
    u8 pad_0x150d8[0x15d06 - 0x150d8];
    bool field_0x15d06;
};
static_assert(__builtin_offsetof(UnkCommanderAI_A2_b71, field_0x150d0) == 0x150d0, "UnkCommanderAI layout");
static_assert(__builtin_offsetof(UnkCommanderAI_A2_b71, field_0x15d06) == 0x15d06, "UnkCommanderAI layout");

// Has the component's owner take hold of its own actor with its grab component.
void fn_71004546e0(UnkCommanderAI_A2_b71* self);
