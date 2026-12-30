#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// base::global::CRntVector<u16>'s layout, with its defaults, a copy, a move and a destructor. UnkU16Array_b0228
// (game/UnkU16Array_b0228.h), which has only the copy, and UnkBlockVector (game/UnkBlockVector.h), which has only an
// assignment, are other views.
struct UnkU16Array {
    u16* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // base::global::CRntVector's defaults.
    UnkU16Array()
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(0xf),
          allocator(GetDefaultAllocator()) {}
    // Takes the settings, reserves the source's capacity and copies the elements.
    UnkU16Array(const UnkU16Array& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        u32 n = other.capacity;
        if (capacity < n) {
            u16* p = static_cast<u16*>(allocator->Allocate((u64)n * sizeof(u16), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u16));
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u16));
        count = other.count;
    }
    UnkU16Array(UnkU16Array&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkU16Array() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkU16Array) == 0x28, "UnkU16Array layout");
