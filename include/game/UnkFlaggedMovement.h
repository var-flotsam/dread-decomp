#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An enemy's movement component, seen for the flag at +0xf9 and slot 0x260, called when the flag changes. The flag is
// in_air of its base, CMovementComponent (reflected/CMovementComponent.h), which does not declare the slot.
struct UnkFlaggedMovement {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool field_0xf9;

    void vf_0x260() { reinterpret_cast<void (*)(UnkFlaggedMovement*)>(vtable[0x260 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkFlaggedMovement, field_0xf9) == 0xf9, "UnkFlaggedMovement layout");
