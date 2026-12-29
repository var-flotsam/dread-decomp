#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"

// An array that destroys its elements and frees its storage when destroyed.
template <class T>
struct UnkOwnedVector : base::global::CRntVector<T> {
    ~UnkOwnedVector() { this->Free(); }
};
