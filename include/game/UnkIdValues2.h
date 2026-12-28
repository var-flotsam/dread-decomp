#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHandleCallbackSet.h"
#include "types.h"

// An id and two values.
struct UnkIdValues2 {
    base::global::CStrId id;
    u32 a;
    u32 b;

    UnkIdValues2& operator=(const UnkIdValues2& other) {
        id = other.id;
        a = other.a;
        b = other.b;
        return *this;
    }
};
