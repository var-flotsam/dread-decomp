#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Entries of the Kraid AI component's attacker list.
struct UnkKraidAttackNode {
    u8 unk_0x0[0x8];
    void* attack;  // 0x8
    u8 unk_0x10[0x8];
    UnkKraidAttackNode* next;  // 0x18
};
static_assert(sizeof(UnkKraidAttackNode) == 0x20, "UnkKraidAttackNode layout");
