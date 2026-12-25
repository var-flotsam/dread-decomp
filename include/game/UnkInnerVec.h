#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// An inner array: base::global::CRntVector's layout with a move that leaves the source empty.
struct UnkInnerVec {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkInnerVec(UnkInnerVec&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    // Copies another inner array of 4-byte elements: the capacity reserved, then the elements.
    UnkInnerVec(const UnkInnerVec& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        u32 n = other.capacity;
        if (n != 0) {
            void* p = allocator->Allocate((u64)n * 4, 8, flags);
            if (data) {
                __builtin_memcpy(p, data, (u64)count * 4);
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
        __builtin_memcpy(data, other.data, (u64)other.count * 4);
        count = other.count;
    }
};

// An array of arrays, and its copy constructor (unit 1115 of tools/tu_map.py).
typedef base::global::CRntVector<UnkInnerVec> UnkOuterVec;
void CopyConstructNestedRntVector(UnkOuterVec* self, const UnkOuterVec* other);
