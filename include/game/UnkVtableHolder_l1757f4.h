#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkVtableHolder_l1757f4 {
    void** vtable;

    explicit UnkVtableHolder_l1757f4(void** table) : vtable(table) {}
};
