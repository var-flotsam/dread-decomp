#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCreditsLine_ovb0070;

struct UnkCreditsNode_ovb0070 {
    UnkCreditsLine_ovb0070* line;
    UnkCreditsNode_ovb0070* next;
};
