#pragma once

// A read-only float in .rodata, 0.001, that several units use as a tolerance: the 2D compares, and the display
// object's scale setters comparing a scale against 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

extern const f32 g_unk_7101647774;
