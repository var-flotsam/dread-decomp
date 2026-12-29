#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

// An array of 8-byte elements (base::global::CRntVector's layout) on the stack below, which packs
// its arrays after its count, so their words are only 4-byte aligned.
struct __attribute__((packed, aligned(4))) UnkLuaArray {
    u64* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u8 pad_0x15[3];
    u32 flags;
    u32 pad_0x1c;
    base::IAllocator* allocator;

    // Frees the array (the elements need no destruction).
    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void PushBack(u64 value) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        u64* p;
        if (old_capacity < new_capacity) {
            p = static_cast<u64*>(allocator->Allocate((u64)new_capacity * sizeof(u64), 8, flags));
            if (data) {
                memcpy(p, data, (u64)count * sizeof(u64));
                allocator->Free(data);
            }
            n = count;
            data = p;
            capacity = new_capacity;
        } else {
            p = data;
        }
        p[n] = value;
        ++count;
    }
};
static_assert(sizeof(UnkLuaArray) == 0x28, "UnkLuaArray layout");

struct UnkLuaScratchStack {
    u32 count;
    UnkLuaArray entries[1];  // the real number is unknown
};
