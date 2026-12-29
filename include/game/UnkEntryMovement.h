#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the actor's +0x1f8 component is asked for and given back.
struct UnkEntryMovement {
    void** vtable;

    void* vf_0x2a8() { return reinterpret_cast<void* (*)(UnkEntryMovement*)>(vtable[0x2a8 / 8])(this); }
    void vf_0x2b0(void* entry) {
        reinterpret_cast<void (*)(UnkEntryMovement*, void*)>(vtable[0x2b0 / 8])(this, entry);
    }
};
