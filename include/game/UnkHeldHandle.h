#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkHeldHandle {
    WeakHandle* ptr;

    explicit UnkHeldHandle(WeakHandle* p) : ptr(p) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHeldHandle() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return ptr ? ptr->target : nullptr; }
};
