#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// A counted reference to a weak handle.
struct UnkWeakHandleRef_7100705a64 {
    WeakHandle* handle;

    UnkWeakHandleRef_7100705a64(const UnkWeakHandleRef_7100705a64& other) : handle(nullptr) {
        AssignRef(&handle, other.handle);
    }
    ~UnkWeakHandleRef_7100705a64() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};
