#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Two 64-bit words, handed by value (the copy is not trivial).
struct UnkPair_7100068bec {
    u64 field_0x0;
    u64 field_0x8;

    UnkPair_7100068bec(const UnkPair_7100068bec& other) : field_0x0(other.field_0x0), field_0x8(other.field_0x8) {}
};
