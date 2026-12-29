#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"

// A registration in a deferred set (the set pointer, then two cleared words), taken off the set when it is
// destroyed. game/UnkMinimapCallback.h is the same layout without a destructor.
struct UnkDeferredSetEntry {
    base::DeferredSet<void>* set;
    void* field_0x8;
    void* field_0x10;
    ~UnkDeferredSetEntry() {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};
static_assert(sizeof(UnkDeferredSetEntry) == 0x18, "UnkDeferredSetEntry layout");
