#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkListEntry_b256 {
    void* value;
    UnkListEntry_b256* next;
};
