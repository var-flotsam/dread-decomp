#pragma once
// The UnkTU2702 AI component's layout as far as it is known: the owner at 0x30 and the current and
// previous modes at 0x14570.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkModeOwner_l0ff6f4;

struct UnkAIJ_b0144 {
    u8 pad_0x0[0x30];
    UnkModeOwner_l0ff6f4* owner;  // 0x30
    u8 pad_0x38[0x14570 - 0x38];
    u32 mode;      // 0x14570
    u32 previous;  // 0x14574
};
static_assert(__builtin_offsetof(UnkAIJ_b0144, mode) == 0x14570, "layout");
