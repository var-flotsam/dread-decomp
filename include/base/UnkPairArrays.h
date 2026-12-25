#pragma once

// A pair of parallel arrays of 8-byte elements (keys, values) that share a count, a capacity and
// a growth step, allocated from an allocator with the given flags. The
// layout is embedded at +0xf0 of the object behind fn_71002d2740's owner and is also built on its own
// (fn_71002d4e50).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

struct UnkPairElem {
    u32 lo;
    u32 hi;
};

struct UnkPairArrays {
    u64* keys;
    u64* values;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    IAllocator* allocator;

    // Grows both arrays (the old contents are copied bitwise) when the capacity has to change.
    void Grow(u32 new_capacity) {
        u64* new_keys = static_cast<u64*>(allocator->Allocate(static_cast<u64>(new_capacity) * 8, 8, flags));
        u64* new_values = static_cast<u64*>(allocator->Allocate(static_cast<u64>(new_capacity) * 8, 8, flags));
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count << 3);
            allocator->Free(keys);
        }
        if (values) {
            const u64* from = values;
            u64* to = new_values;
            for (u32 i = 0; i < count; ++i, ++from, ++to)
                *to = *from;
            allocator->Free(values);
        }
        keys = new_keys;
        values = new_values;
    }
};

}  // namespace base
