#pragma once

// One of the boss rush and survival configuration's arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSurvivalArray_b42a3 {
    void* data;
    u32 count;
    u32 capacity;
    u32 field_0x10;
    u32 field_0x14;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    void Init() {
        data = nullptr;
        count = 0;
        capacity = 0;
        field_0x10 = 0;
        field_0x14 = 0;
        step = 10;
        flags = 0xe;
        allocator = GetDefaultAllocator();
    }

    // Takes the other's storage and settings, leaving it empty.
    // CLEANUP(steering): fixed-store: the count and the capacity are copied as one word
    void MoveFrom(UnkSurvivalArray_b42a3& other) {
        data = other.data;
        // The count and the capacity are copied as one word.
        __builtin_memcpy(&count, &other.count, sizeof(count) + sizeof(capacity));
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        step = other.step;
        flags = other.flags;
        allocator = other.allocator;
        other.field_0x10 = 0;
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
};
