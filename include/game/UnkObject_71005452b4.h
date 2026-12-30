#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object at +0x14780 of the E.M.M.I.'s AI component, and the one at +0x14880.
struct UnkObject_71005452b4 {
    void** vtable;

    void vf_0x20(bool value) { reinterpret_cast<void (*)(UnkObject_71005452b4*, bool)>(vtable[0x20 / 8])(this, value); }
};
