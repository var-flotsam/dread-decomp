#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A point of a plankton emitter: its render instance (a handle in the render manager; fn_710080d024
// creates one per point) and whether it is shown.
struct UnkPlanktonPoint_l808234 {
    u64 handle = 0;
    u64 field_0x8 = 0;
    bool active = false;

    UnkPlanktonPoint_l808234() {}
};
static_assert(sizeof(UnkPlanktonPoint_l808234) == 0x18, "UnkPlanktonPoint_l808234 layout");
