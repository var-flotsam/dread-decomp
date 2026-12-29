#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

// What fn_71001ee1f0 builds: an allocator, its flags and a word, a base::global::CRntVector of pointers whose count
// is a prime, and two pointers.
struct UnkPrimeSizedPointers_71001ee1f0 {
    base::IAllocator* allocator0;
    u32 flags0;
    u32 field_0xc;
    void** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x24;
    u32 flags;
    base::IAllocator* allocator;
    void* field_0x38;
    void* field_0x40;

    // Sized to `n`, or to the next prime above it when `n` is not a prime.
    __attribute__((always_inline)) UnkPrimeSizedPointers_71001ee1f0(u32 n, base::IAllocator* alloc, u32 fl) {
        if (alloc) {
            allocator0 = alloc;
            flags0 = fl;
            field_0xc = 0;
            data = nullptr;
            count = 0;
            capacity = 0;
            step = 10;
            field_0x24 = true;
            flags = fl;
        } else {
            allocator0 = GetDefaultAllocator();
            flags0 = fl;
            field_0xc = 0;
            data = nullptr;
            count = 0;
            capacity = 0;
            step = 10;
            field_0x24 = true;
            flags = fl;
            alloc = GetDefaultAllocator();
        }
        allocator = alloc;
        field_0x38 = nullptr;
        field_0x40 = nullptr;
        if (!fn_71000669a0(n))
            n = fn_7100066930(n);
        Resize(n);
    }

    // Grows or shrinks the array to `n` pointers, the new ones null.
    void Resize(u32 n) {
        u32 c = count;
        if (c < n) {
            void** p;
            if (capacity < n) {
                p = static_cast<void**>(allocator->Allocate((u64)n * sizeof(void*), 8, flags));
                if (data) {
                    memcpy(p, data, (u64)count * sizeof(void*));
                    allocator->Free(data);
                }
                c = count;
                data = p;
                capacity = n;
            } else {
                p = data;
            }
            memset(p + c, 0, (u64)(n - c) * sizeof(void*));
        } else if (c <= n) {
            return;
        }
        count = n;
    }
};
