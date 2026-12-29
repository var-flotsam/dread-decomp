#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGoliathXOwner_l588474 {
    u8 pad_0x0[0x220];
    void* field_0x220;  // the animations
};

struct UnkGoliathXAI_l588474 {
    u8 pad_0x0[0x30];
    UnkGoliathXOwner_l588474* owner;  // +0x30
    u8 pad_0x38[0x14b60 - 0x38];
    u8 bombs[0x90];  // +0x14b60, the bombs attack
    u8 field_0x14bf0[0x90];
    u8 pad_0x14c80[0x14cc0 - 0x14c80];
    f32 motion_height;  // +0x14cc0
};
static_assert(__builtin_offsetof(UnkGoliathXAI_l588474, motion_height) == 0x14cc0, "UnkGoliathXAI_l588474 layout");
