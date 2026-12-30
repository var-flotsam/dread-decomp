#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"

// A refcounted pointer cleared after the release (base::UnkRefPtrMember in base/UnkDestructors.h is not cleared).
struct UnkRefPtr_71002ac36c {
    base::RefCounted* ptr;

    ~UnkRefPtr_71002ac36c() {
        if (base::RefCounted* held = ptr) {
            if (--held->ref_count == 0)
                held->Delete();
            ptr = nullptr;
        }
    }
};
