#pragma once

// The callback-set array of game/UnkCallbackSetVector.h as the files that only pass it on see it,
// and the array's out-of-line Reserve (fn_71011143d8, defined in src/game_s7/fn_71011143d8.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkCallbackSetVector;

void fn_71011143d8(UnkCallbackSetVector* v, u32 n);
