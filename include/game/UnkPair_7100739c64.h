#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The pair at +0x50 of what fn_7100739c64 returns, read as one 64-bit word.
struct UnkPair_7100739c64 {
    u64 bits;
    s32 Low() const { return (s32)bits; }
    u32 High() const { return (u32)(bits >> 32); }
};
