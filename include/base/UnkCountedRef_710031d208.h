#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"

// A base::CountedRef assigned out of line (fn_710031d208). UnkAssignedLinkHandle (game/UnkAssignedLinkHandle.h) is a
// link's.
struct UnkCountedRef_710031d208 {
    base::CountedRef field_0x0;
    UnkCountedRef_710031d208& operator=(const UnkCountedRef_710031d208& other) {
        fn_710031d208(&field_0x0, &other.field_0x0);
        return *this;
    }
};
