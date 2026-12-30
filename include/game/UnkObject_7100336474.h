#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the pointers from CAbilitySonar's +0x3d8 on point to: fn_7100335458 and fn_7100336474 call each one's vtable
// slot 0x20.
struct UnkObject_7100336474 {
    struct VTable {
        void* slots[4];
        void (*vf_0x20)(UnkObject_7100336474* self);
    };
    VTable* vtable;
};
