#pragma once

// The object at +0x1f0 of an actor as the follow-path actions of the behaviour tree see it
// (fn_7100387680, fn_71003dd084, fn_710060e888): they copy the 12 bytes at +0x40 (a position,
// moved as a word pair) into the AI component (game/UnkAIComponent.h, +0x14678).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkSource {
    u8 pad_0x0[0x40];
    u64 field_0x40;
    u32 field_0x48;
};
static_assert(__builtin_offsetof(UnkSource, field_0x48) == 0x48, "UnkSource placeholder layout");
