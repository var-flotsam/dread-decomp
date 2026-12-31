#pragma once

// A vector with a fixed capacity N, its count first and its elements stored in place after it.
//
// The name is inferred: no reflection type, RTTI name or string names a fixed-capacity collection (the
// collections the reflection registers by name are CRntVector, CRntDictionary, CRntSmallDictionary,
// CRntPooledDictionary, CPooledList and CArray, whose capacity is an enum's count, none of this layout).
// Holders: the Hecathon plankton component's emitters (ten) and each emitter's points, the Chozombie
// component's ten trails, and CCharClassSwarmControllerComponent's three lists of up to ten string ids
// (0x54 bytes each: a 32-bit count and ten ids), which the swarm controller's destructor
// (fn_7100736e4c) empties element by element.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "types.h"

namespace base {

template <class T, u32 N>
struct FixedVector {
    u32 count;
    u8 storage[sizeof(T) * N];

    FixedVector() : count(0) {}

    T* items() { return reinterpret_cast<T*>(storage); }

    // The element at `i`, default-constructing the ones up to it when the vector is shorter.
    T& At(u32 i) {
        u32 n = i + 1;
        if (n > count) {
            for (u32 j = count; j < n; ++j)
                new (&reinterpret_cast<T*>(&storage)[j]) T();
            count = n;
        }
        return items()[i];
    }

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            items()[i].~T();
        count = 0;
    }

    ~FixedVector() { Clear(); }
};

}  // namespace base
