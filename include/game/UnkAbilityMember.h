#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The member at +0x10 of an ability.
struct UnkAbilityMember {  // vtable g_unk_7101a22650
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
};
static_assert(sizeof(UnkAbilityMember) == 0x28, "UnkAbilityMember layout");
