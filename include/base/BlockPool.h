#pragma once

// A block pool: an allocator handing out fixed-size blocks of one buffer taken from `parent`, through
// its free list (base/BlockFreeList.h). Pooled lists and hash sets embed one and make it their node
// allocator (base/UnkCloneHelpers.h, base/global/ChainedHashSet.h). Its virtual functions (the table at
// g_block_pool_vtable) allocate a block (popping the free list and counting it in `used_blocks`), free
// one (pushing it back unless `ignore_frees` is set, and uncounting it), say whether a pointer is in the
// buffer, and report `used_blocks` and `elem * used_blocks`. The game has no RTTI and no string names
// the type: its name and its members' are inferred from that use.

#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

// An allocator handing out blocks of a buffer taken from `parent`.
struct BlockPool {
    char* vtable;
    IAllocator* parent;
    BlockFreeList blocks;
    u32 used_blocks;    // blocks handed out and not freed yet
    // When set, a freed block is only uncounted, not pushed back on the free list. Every owner sets it
    // before it frees its nodes one by one on destruction, as the whole buffer goes right after.
    bool ignore_frees;

    void Init() {
        vtable = g_block_pool_vtable + 0x10;
        parent = nullptr;
        BlockFreeList_Construct(&blocks);
    }
    ~BlockPool() {
        vtable = g_block_pool_vtable + 0x10;
        Release();
    }
    void Release() {
        if (void* b = blocks.buffer) {
            BlockFreeList_Reset(&blocks);
            parent->Free(b);
            parent = nullptr;
        }
    }
};

}  // namespace base
