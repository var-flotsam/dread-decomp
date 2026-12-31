#pragma once

// An array's iterator: one element pointer, passed and returned by value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base {

template <class T>
struct UnkPtrIter {
    T* ptr;

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    UnkPtrIter& operator++() {
        ++ptr;
        return *this;
    }
    bool operator!=(const UnkPtrIter& other) const { return ptr != other.ptr; }
    s64 operator-(const UnkPtrIter& other) const { return ptr - other.ptr; }
};

}  // namespace base
