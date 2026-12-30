#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"

// An array of bools; freed on destruction.
struct UnkBoolArray_71009d2dc0 : base::global::CRntVector<bool> {
    UnkBoolArray_71009d2dc0() : base::global::CRntVector<bool>(0xf) {}
    ~UnkBoolArray_71009d2dc0() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
