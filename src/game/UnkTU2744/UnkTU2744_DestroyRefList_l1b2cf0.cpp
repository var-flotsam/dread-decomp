// Unit 2744 (gui/scripts/guimanager.lua): the destructor of a pooled list of counted references: the
// nodes are released twice (as the derived and then the base class), the block pool is torn down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2744.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101cb58c8[];  // the derived vtable

struct UnkRefNode_l1b2cf0 {
    WeakHandle* handle;
    UnkRefNode_l1b2cf0* next;
};

struct UnkRefPool_l1b2cf0 {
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

struct UnkRefList_l1b2cf0 {
    void** vtable;
    u32 count;
    UnkRefNode_l1b2cf0* head;
    UnkRefNode_l1b2cf0* tail;
    u32 flags;
    base::IAllocator* allocator;
    base::IAllocator* pool_source;
    UnkRefPool_l1b2cf0 pool;  // +0x38
    u32 field_0x70;
    bool field_0x74;
    void* pad_0x78;
};
static_assert(sizeof(UnkRefList_l1b2cf0) == 0x80, "placeholder layout");

static inline void FreeNodes(UnkRefList_l1b2cf0* list) {
    for (UnkRefNode_l1b2cf0* n = list->head; n;) {
        UnkRefNode_l1b2cf0* next = n->next;
        if (WeakHandle* p = n->handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
        list->allocator->Free(n);
        n = next;
    }
}

void fn_71011b2cf0(UnkRefList_l1b2cf0* self) {
    self->vtable = &g_unk_7101cb58c8[2];
    self->field_0x74 = true;
    FreeNodes(self);
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    self->pool.vtable = g_block_pool_vtable + 0x10;
    self->allocator = nullptr;
    self->pool.Destroy();
    self->vtable = &g_unk_7101cb58e8[2];
    FreeNodes(self);
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}
