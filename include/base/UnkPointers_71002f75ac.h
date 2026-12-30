#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

// base::global::CRntVector's layout, without its member initialisers.
struct UnkPointerArray_71002f75ac {
    void** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

// What fn_71002f75ac builds: a base::global::CRntVector of pointers (step 10, the given flags, the given allocator or
// the default one) followed by a word -1, a cleared pointer, the allocator again (asked for a second time when none was
// given), the flags and the pair (0, 1); the array is then resized to 11 cleared pointers.
struct UnkPointers_71002f75ac {
    UnkPointerArray_71002f75ac pointers;
    s32 field_0x28;
    void* field_0x30;
    base::IAllocator* allocator;
    u32 flags;
    u32 field_0x44;
    u32 field_0x48;

    __attribute__((always_inline)) UnkPointers_71002f75ac(base::IAllocator* alloc, u32 fl) {
        pointers.data = nullptr;
        pointers.count = 0;
        pointers.capacity = 0;
        pointers.step = 10;
        pointers.field_0x14 = true;
        pointers.flags = fl;
        if (alloc) {
            pointers.allocator = alloc;
            field_0x28 = -1;
            field_0x30 = nullptr;
            allocator = alloc;
        } else {
            pointers.allocator = GetDefaultAllocator();
            field_0x28 = -1;
            field_0x30 = nullptr;
            allocator = GetDefaultAllocator();
        }
        flags = fl;
        field_0x44 = 0;
        field_0x48 = 1;
        Resize(11);
    }

    void Resize(u32 n) {
        if (pointers.count < n) {
            if (pointers.capacity < n) {
                void** p = static_cast<void**>(
                    pointers.allocator->Allocate((u64)n * sizeof(void*), 8, pointers.flags));
                if (void** old = pointers.data) {
                    u64 j = 0;
                    for (u32 i = 0; i < pointers.count; ++i, ++j)
                        memcpy(&p[j], &old[j], sizeof(void*));
                    pointers.allocator->Free(pointers.data);
                }
                pointers.capacity = n;
                pointers.data = p;
            }
            for (u32 i = pointers.count; i < n; i++)
                pointers.data[i] = nullptr;
            pointers.count = n;
        } else if (n < pointers.count) {
            pointers.count = n;
        }
    }
};
