#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// A reference to a handle that is known to exist, released at the end of its scope.
struct HeldHandle {
    WeakHandle* ptr;

    explicit HeldHandle(WeakHandle* handle) : ptr(handle) { ++ptr->ref_count; }
    ~HeldHandle() {
        if (--ptr->ref_count == 0)
            ptr->vf_0x10();
    }
};
