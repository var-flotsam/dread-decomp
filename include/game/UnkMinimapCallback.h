#pragma once

// A callback of the minimap's owner (0x18 bytes): the set it was added to, the object and the function. The
// owner has twenty, and points two global ones at itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMinimapCallback {
    void* set;
    void* object;
    void (*fn)(void*);

    // Leaves the set (`remove` is that set's removal).
    template <class Remove>
    void Leave(Remove remove) {
        if (set) {
            remove(this);
            set = nullptr;
        }
    }
};
static_assert(sizeof(UnkMinimapCallback) == 0x18, "UnkMinimapCallback layout");

extern UnkMinimapCallback g_unk_71727cbd60;
extern UnkMinimapCallback g_unk_71727cbd78;
