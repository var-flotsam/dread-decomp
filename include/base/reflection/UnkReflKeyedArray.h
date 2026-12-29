#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// The layout of CClass::m_functions (a CRntSmallDictionary): values and their names, side by side.
template <class T>
struct UnkReflKeyedArray {
    T* data;
    base::global::CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkReflKeyedArray(const UnkReflKeyedArray& other)
        : data(other.data), keys(other.keys), count(other.count), capacity(other.capacity), step(other.step),
          flags(other.flags), allocator(other.allocator) {}

    // The element named `key`, or End().
    T* Find(const base::global::CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &data[i];
        return &data[count];
    }
    T* End() { return &data[count]; }
};
