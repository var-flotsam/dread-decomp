#pragma once

// A block pool: an allocator handing out fixed-size blocks of one buffer taken from `parent`, through
// its free list (base/BlockFreeList.h). Pooled lists and hash sets embed one and make it their node
// allocator (base/UnkCloneHelpers.h, base/global/ChainedHashSet.h). The game has no RTTI and no string
// names the type: its name and its members' are inferred from what its virtual functions do.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

// An allocator handing out blocks of a buffer taken from `parent`. Its virtual table (0x7101a1a4c8,
// address point +0x10) has 26 slots: the 25 of the allocator interface (base/global/CRntVector.h) and
// one of its own, GetParent. Each slot function is declared below, in table order, under its address. No
// other table derives from it, so the class is final: its owners destroy it directly
// (`pool->~BlockPool()`), never through the table.
struct BlockPool final : IAllocator {  // vtable g_block_pool_vtable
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
    void SetOwnerThread(nn::os::ThreadType* thread) override;
    nn::os::ThreadType* GetOwnerThread() override;
    // Slot 8 (0x7100075684): a block, when `size` fits in one; counted in `used_blocks`.
    void* Allocate(u64 size, u64 align, u32 flags) override;
    // Slot 9 (0x71000756d4): returns the block to the free list (unless `ignore_frees` is set or the block
    // is not in the buffer) and uncounts it.
    void Free(void* ptr) override;
    // Slot 10 (0x7100075728): 0.
    u64 GetAllocationSize(void* ptr) override;
    // Slot 11 (0x7100075730): whether `ptr` is in the buffer.
    bool Contains(const void* ptr) override;
    // Documented unknown (base::IAllocator::vf_0x60): slot 12, empty here (0x7100075758).
    void vf_0x60() override;
    // Documented unknown (base::IAllocator::vf_0x68): slot 13, empty here (0x710007575c).
    void vf_0x68() override;
    // Documented unknown (base::IAllocator::vf_0x70): slot 14, empty here (0x7100075760).
    void vf_0x70() override;
    // Slots 15 and 17 (0x7100075764, 0x7100075774): `used_blocks`; slot 16 (0x710007576c) clears it.
    u32 GetUsedBlockCount() override;
    void ResetUsedBlockCount() override;
    u32 GetAllocationCount() override;
    // Slot 18 (0x710007577c): the buffer size less the used size.
    u64 GetFreeSize() override;
    // Slots 19 and 20 (0x71000757bc, 0x71000757c8): `blocks.elem * used_blocks`, slot 19 by calling 20.
    u64 GetPeakUsedSize() override;
    u64 GetUsedSize() override;
    // Slot 21 (0x71000757d8): `blocks.size`, the buffer size.
    u64 GetTotalSize() override;
    // Documented unknown (base::IAllocator::vf_0xb0): slot 22, returns 0 here (0x71000757e0).
    u64 vf_0xb0() override;
    // Documented unknown (base::IAllocator::vf_0xb8): slot 23, returns 0 here (0x71000757e8).
    u64 vf_0xb8() override;
    // Slot 24 (0x71000757f0): `blocks.elem`, the block size.
    u64 GetMaxAllocationSize() override;
    // Slot 25 (0x71000757f8), the pool's own: `parent`, the allocator its buffer came from. Nothing calls
    // it: no direct branch reaches it, and no call through a table at 0xc8 is on a block pool.
    virtual IAllocator* GetParent();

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
    // When set, a freed block is only uncounted, not pushed back on the free list. Owners set it on
    // destruction before they free their nodes one by one, as the whole buffer goes right after (0x71000800dc,
    // fn_71000fc7cc); the string pool's destructor fn_7100080004 has freed its nodes by then.
    bool ignore_frees;
};
static_assert(sizeof(BlockPool) == 0x40, "BlockPool layout");

}  // namespace base
