#pragma once

// A block pool: an allocator handing out fixed-size blocks of one buffer taken from `parent`, with
// its free list (base/UnkBlockFreeList.h). Pooled lists and hash sets embed one next to their
// allocator (base/UnkCloneHelpers.h, base/global/UnkBucketSet.h). Name and layout are placeholders
// inferred from the code.

#include "base/UnkBlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

// An allocator handing out blocks of a buffer taken from `parent`.
struct UnkBlockPool {
    char* vtable;
    IAllocator* parent;
    UnkBlockFreeList blocks;
    u32 field_0x38;
    bool field_0x3c;

    void Init() {
        vtable = g_unk_7101a1a4c8 + 0x10;
        parent = nullptr;
        fn_710008377c(&blocks);
    }
    ~UnkBlockPool() {
        vtable = g_unk_7101a1a4c8 + 0x10;
        Release();
    }
    void Release() {
        if (void* b = blocks.buffer) {
            fn_71000837f4(&blocks);
            parent->Free(b);
            parent = nullptr;
        }
    }
};

}  // namespace base
