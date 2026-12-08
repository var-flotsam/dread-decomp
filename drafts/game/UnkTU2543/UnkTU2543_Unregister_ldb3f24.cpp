// Unit 2543 (tools/tu_map.py): drops one reference to a path registered with the registry, and when it
// was the last, unlinks its node, destroys it and frees it. Names and layouts are placeholders.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkPathRegistry.h"
#include "types.h"

using namespace base::global;

struct UnkTree_b0238;
void fn_71003aa538(UnkTree_b0238* self);
void fn_7101046ac0(CBlackboard* self);

struct UnkPathNode_b0238 {
    CFilePathStrId key;
    s32 refs;
    u8 pad_0xc[4];
    u8 board[0xf0];  // 0x10
    u8 tree[0xa0];   // 0x100
    UnkPathNode_b0238* next;  // 0x1a0

    void Destroy() {
        fn_71003aa538(reinterpret_cast<UnkTree_b0238*>(tree));
        fn_7101046ac0(reinterpret_cast<CBlackboard*>(board));
        StringPool* pool = g_file_path_pool;
        if (pool) {
            StringPoolEntry* d = key.data;
            if (d && d != &pool->empty) {
                --d->ref_count;
                if (key.data->ref_count == 0) {
                    StringPool_Release(pool, key.data);
                    pool = g_file_path_pool;
                }
            }
            key.data = &pool->empty;
        }
    }
};
static_assert(sizeof(UnkPathNode_b0238) == 0x1a8, "layout");

struct UnkPathRegistry {
    char* vtable;
    u32 count;
    UnkPathNode_b0238* head;
    UnkPathNode_b0238* tail;
    base::IAllocator* allocator;
    u32 flags;
    u8 pad_0x2c[4];
    char* pool_vtable;
    base::IAllocator* pool_allocator;
    BlockFreeList pool;
    u32 field_0x68;
    bool clearing;

    void FreeNodes() {
        for (UnkPathNode_b0238* n = head; n;) {
            UnkPathNode_b0238* next = n->next;
            n->Destroy();
            allocator->Free(n);
            n = next;
        }
    }
};

// The registry's node holding `key`, or null.
static inline UnkPathNode_b0238* Find(UnkPathRegistry* self, const CFilePathStrId& key) {
    for (UnkPathNode_b0238* n = self->head; n; n = n->next) {
        if (n->key.data == key.data)
            return n;
    }
    return nullptr;
}

// Unlinks `node` from the registry, destroys it and frees it.
static inline void Erase(UnkPathRegistry* self, UnkPathNode_b0238* node) {
    UnkPathNode_b0238* last = nullptr;
    UnkPathNode_b0238* it = self->head;
    while (it) {
        UnkPathNode_b0238* prev = last;
        last = it;
        it = it->next;
        if (last != node)
            continue;
        if (prev)
            prev->next = it;
        else
            self->head = it;
        if (prev && self->tail == node)
            self->tail = prev;
        if (--self->count == 0) {
            self->head = nullptr;
            self->tail = nullptr;
        }
        if (node) {
            node->Destroy();
            self->allocator->Free(node);
        }
        break;
    }
}

void fn_7100db3f24(UnkPathRegistry* self, CFilePathStrId* id) {
    UnkPathNode_b0238* found = Find(self, *id);
    if (--found->refs != 0)
        return;
    UnkPathNode_b0238* node = Find(self, found->key);
    if (!node)
        return;
    Erase(self, node);
}
