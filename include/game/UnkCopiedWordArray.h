#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// An array of words in base::global::CRntVector's layout, copied with its settings.
struct UnkCopiedWordArray {
    u32* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkCopiedWordArray() = default;
    UnkCopiedWordArray(const UnkCopiedWordArray& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u32));
        count = other.count;
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            u32* p = static_cast<u32*>(allocator->Allocate((u64)n * sizeof(u32), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u32));
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
};
