#pragma once

// SDropProbabilities (reflected/SDropProbabilities.h lays it out): what an enemy or a block drops and how likely each
// thing is. fn_71007c7ddc is its default constructor, which gives each member its reflection's default. tools/tu_map.py
// unit 1224, 0x71007c5e88-0x71007c86a0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/SDropProbabilities.h"

void fn_71007c7ddc(void*);
