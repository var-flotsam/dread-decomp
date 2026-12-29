#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"

// A reference to a counted object, released when the count drops to zero.
struct UnkBallHitRef_l5cf2e8 {
    base::RefCounted* ptr;

    UnkBallHitRef_l5cf2e8() : ptr(nullptr) {}
    ~UnkBallHitRef_l5cf2e8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
