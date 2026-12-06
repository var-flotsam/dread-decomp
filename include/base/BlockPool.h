#pragma once

// A block pool: an allocator handing out fixed-size blocks of one buffer taken from `parent`, through
// its free list (base/BlockFreeList.h). Pooled lists and hash sets embed one and make it their node
// allocator (base/UnkCloneHelpers.h, base/global/ChainedHashSet.h). The game has no RTTI and no string
// names the type: its name and its members' are inferred from what its virtual functions do.

#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

// An allocator handing out blocks of a buffer taken from `parent`. Its virtual table (0x7101a1a4c8,
// address point +0x10) has 26 slots: the 25 of the allocator interface (base/global/CRntVector.h) and
// one of its own (slot 25, 0x71000757f8, returns `parent`), which is not declared here as nothing in the
// source calls it. The slot functions are matched under their addresses. Slots the interface does not
// declare (12 to 24) count the blocks in use (`used_blocks`) and the bytes in use (`elem * used_blocks`),
// free and in total, and return the block size. No other table derives from it, so the class is final:
// its owners destroy it directly (`pool->~BlockPool()`), never through the table.
struct BlockPool final : IAllocator {  // vtable g_unk_7101a1a4c8
    // Every owner builds the pool in this order: the free list is cleared by a call, and the count and
    // flag are stored after it.
    BlockPool() : parent(nullptr) {
        BlockFreeList_Construct(&blocks);
        used_blocks = 0;
        ignore_frees = false;
    }
    // Slot 0 (0x71000755bc): frees the buffer.
    ~BlockPool() override { Release(); }

    // Slots 2 to 7 (0x7100075664 to 0x710007567c): the pool needs no set-up or take-down, is never
    // disabled and serves any thread.
    void Initialize(void* begin, void* end, const char* name, u64 arg) override;
    void Finalize() override;
    void SetAllocationDisabled(bool disabled) override;
    bool IsAllocationDisabled() override;
    void SetOwnerThread(void* thread) override;
    void* GetOwnerThread() override;
    // Slot 8 (0x7100075684): a block, when `size` fits in one; counted in `used_blocks`.
    void* Allocate(u64 size, u64 align, u32 flags) override;
    // Slot 9 (0x71000756d4): returns the block to the free list (unless `ignore_frees` is set or the block
    // is not in the buffer) and uncounts it.
    void Free(void* ptr) override;
    // Slot 10 (0x7100075728): 0.
    u64 GetAllocationSize(void* ptr) override;
    // Slot 11 (0x7100075730): whether `ptr` is in the buffer.
    bool Contains(const void* ptr) override;

    // Frees the buffer through `parent`, leaving the pool empty.
    void Release() {
        if (void* b = blocks.buffer) {
            BlockFreeList_Reset(&blocks);
            parent->Free(b);
            parent = nullptr;
        }
    }

    IAllocator* parent;
    BlockFreeList blocks;
    u32 used_blocks;    // blocks handed out and not freed yet
    // When set, a freed block is only uncounted, not pushed back on the free list. Every owner sets it
    // before it frees its nodes one by one on destruction, as the whole buffer goes right after.
    bool ignore_frees;
};
static_assert(sizeof(BlockPool) == 0x40, "BlockPool layout");

}  // namespace base
