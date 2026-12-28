#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPadInput;

// The input holder g_unk_7101d47340 (0x48 bytes), as far as its first word.
struct UnkInputHolder {
    UnkPadInput* input;
};
