#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id whose move assignment releases the old id (leaving the empty one) before it takes the other's.
struct UnkTakenStrId : base::global::CStrId {
    UnkTakenStrId& operator=(UnkTakenStrId&& other) {
        ReleaseAndTake(other);
        return *this;
    }
};
