#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An element of the list below. UnkKraidAttackNode (game/UnkKraidAttackNode.h) is another view, up to the +0x18 link.
struct UnkAttackElement_7100585e38 {
    u8 pad_0x0[0x8];
    void* attack;  // 0x8
    u8 pad_0x10[0x8];
    UnkAttackElement_7100585e38* field_0x18;
    UnkAttackElement_7100585e38* field_0x20;
};

// The list at +0x1170 of an actor's AI component (the actor's +0x240), as fn_7100585e38 reads it: its elements are
// linked both ways, from the one at +0x8 to the one at +0x10 by their +0x18, and back by their +0x20.
struct UnkAttackList_7100585e38 {
    u32 count;
    UnkAttackElement_7100585e38* field_0x8;
    UnkAttackElement_7100585e38* field_0x10;

    // The element `n` places from the one at +0x8 (there must be one), walking from the nearer end.
    UnkAttackElement_7100585e38* At(u32 n) {
        UnkAttackElement_7100585e38* element;
        if (n < count / 2) {
            element = field_0x8;
            for (u32 i = 0; i < n; ++i)
                element = element->field_0x18;
        } else {
            element = field_0x10;
            for (u32 left = count; --left != n;)
                element = element->field_0x20;
        }
        return element;
    }
};
static_assert(sizeof(UnkAttackList_7100585e38) == 0x18, "UnkAttackList_7100585e38 layout");
