#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"

// The resolved handle of a link, assigned out of line (fn_710031d208).
struct UnkAssignedLinkHandle {
    base::CountedRef handle;
    UnkAssignedLinkHandle& operator=(const UnkAssignedLinkHandle& other) {
        const base::CountedRef* from = &other.handle;
        fn_710031d208(&handle, from);
        return *this;
    }
};
