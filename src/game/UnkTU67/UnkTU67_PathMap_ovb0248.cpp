// A unit of tools/tu_map.py (67, no reliable name): the pooled map of file-path ids (a chained map
// over a block pool, nodes keeping a string id and a list) torn down by its reset, and the node
// clear that reset calls.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkIdList_b0248 {
    CFilePathStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // The id's destructor, with the decrement and the test in two steps.
    static void Release(CFilePathStrId& id) {
        StringPool* pool = g_file_path_pool;
        if (pool) {
            if (id.data && id.data != &pool->empty) {
                --id.data->ref_count;
                if (id.data->ref_count == 0) {
                    StringPool_Release(pool, id.data);
                    pool = g_file_path_pool;
                }
            }
            id.data = &pool->empty;
        }
    }
    void Clear() {
        for (u32 i = 0; i < count; ++i)
            Release(data[i]);
        count = 0;
    }
    void Free() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkPathNode_b0248 {
    StringPoolEntry* key;  // 0x0
    void* storage;       // 0x8: a list's array
    u32 unk_0x10;        // its count
    u32 unk_0x14;        // its capacity
    u8 unk_0x18[0x10];
    base::IAllocator* allocator;  // 0x28
    UnkPathNode_b0248* next;        // 0x30
};
static_assert(__builtin_offsetof(UnkPathNode_b0248, next) == 0x30, "layout");

struct UnkPooledPathMap_b0248 {
    base::IAllocator* allocator;  // 0x0
    u32 flags;                      // 0x8
    u32 count;                      // 0xc
    base::global::CRntVector<UnkPathNode_b0248*> buckets;  // 0x10 (data, count, capacity, ..., allocator at 0x30)
    UnkPathNode_b0248* tail;  // 0x38
    UnkPathNode_b0248* head;  // 0x40
    void* vtable;                         // 0x48
    base::IAllocator* pool_allocator;  // 0x50
    BlockFreeList free_list;          // 0x58
    u8 pad_0x80[0x4];
    bool field_0x84;
    u8 pad_0x85[0x3];
    UnkIdList_b0248 ids;  // 0x88
};
static_assert(__builtin_offsetof(UnkPooledPathMap_b0248, ids) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkPooledPathMap_b0248, free_list) == 0x58, "layout");

void ClearStringKeyedListMapNodes(UnkPooledPathMap_b0248* self);

void fn_710008b924(UnkPooledPathMap_b0248* self) {
    self->ids.Clear();
    ClearStringKeyedListMapNodes(self);
    self->ids.Free();
    self->field_0x84 = true;
    ClearStringKeyedListMapNodes(self);
    self->allocator = nullptr;
    self->vtable = g_block_pool_vtable + 0x10;
    if (void* buffer = self->free_list.buffer) {
        BlockFreeList_Reset(&self->free_list);
        self->pool_allocator->Free(buffer);
        self->pool_allocator = nullptr;
    }
    ClearStringKeyedListMapNodes(self);
    self->buckets.Free();
}

// The list of all nodes runs through +0x30.
void ClearStringKeyedListMapNodes(UnkPooledPathMap_b0248* self) {
    if (!self->count)
        return;
    for (UnkPathNode_b0248* n = self->head; n;) {
        UnkPathNode_b0248* next = n->next;
        if (n->storage) {
            n->unk_0x10 = 0;
            n->allocator->Free(n->storage);
            n->unk_0x14 = 0;
        }
        if (StringPool* pool = g_file_path_pool) {
            if (n->key && n->key != &pool->empty) {
                --n->key->ref_count;
                if (n->key->ref_count == 0) {
                    StringPool_Release(pool, n->key);
                    pool = g_file_path_pool;
                }
            }
            n->key = &pool->empty;
        }
        self->allocator->Free(n);
        n = next;
    }
    memset(self->buckets.data, 0, (u64)self->buckets.capacity * 8);
    self->count = 0;
    self->tail = nullptr;
    self->head = nullptr;
}
