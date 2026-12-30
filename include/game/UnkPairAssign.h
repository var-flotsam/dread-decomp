#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPair.h"

// Assigns a pair's two words one after the other.
static inline void AssignPairWords(UnkPair* to, const UnkPair& from) {
    to->field_0x0 = from.field_0x0;
    to->field_0x8 = from.field_0x8;
}
