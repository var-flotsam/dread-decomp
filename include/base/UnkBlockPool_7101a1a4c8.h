#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A block pool: a free list over one buffer taken from `parent`. It is the first 0x38 bytes of a base::BlockPool
// (base/BlockPool.h), with the vtable as a word that Destroy stores.
struct UnkBlockPool_7101a1a4c8 {
    char* vtable;
    base::IAllocator* parent;
    BlockFreeList blocks;

    void Destroy() {
        vtable = g_block_pool_vtable + 0x10;
        if (void* buffer = blocks.buffer) {
            BlockFreeList_Reset(&blocks);
            parent->Free(buffer);
            parent = nullptr;
        }
    }
};
static_assert(sizeof(UnkBlockPool_7101a1a4c8) == 0x38, "UnkBlockPool_7101a1a4c8 layout");
