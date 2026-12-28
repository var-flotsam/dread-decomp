// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkHashView_b0213.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapValue_b0213 {
    base::global::StringPoolEntry* id;
    void* ptr;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u8 field_0x1c;
    u32 field_0x20;
    u64 field_0x28;

    UnkMapValue_b0213(UnkMapValue_b0213&& o)
        : id(o.id) {
        void* p = o.ptr;
        base::global::StringPoolEntry* empty = &g_string_pool->empty;
        o.id = empty;
        ptr = p;
        field_0x10 = o.field_0x10;
        field_0x14 = o.field_0x14;
        field_0x18 = o.field_0x18;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        field_0x28 = o.field_0x28;
        o.ptr = nullptr;
        o.field_0x10 = 0;
        o.field_0x14 = 0;
    }
};

struct UnkMapNode_b0213 {
    CStrId key;
    UnkMapValue_b0213 value;
    UnkMapNode_b0213* next;
    UnkMapNode_b0213* prev;
    UnkMapNode_b0213* chain;
};

struct UnkMap_b0213 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    UnkMapNode_b0213** buckets;
    u32 bucket_count;
    u32 bucket_capacity;
    u8 pad_0x20[0x18];
    UnkMapNode_b0213* tail;
    UnkMapNode_b0213* head;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_7101005fcc(UnkMap_b0213* self, const CStrId* key, UnkMapValue_b0213* value) {
    UnkMapNode_b0213** slot = nullptr;
    if (self->bucket_count) {
        u64 h = reinterpret_cast<const UnkHashView_b0213*>(key->data)->hash;
        u32 i = ((u32)(h >> 32) ^ (u32)h) % self->bucket_capacity;
        slot = &self->buckets[i];
    }
    UnkMapNode_b0213* chain = *slot;
    auto* n = static_cast<UnkMapNode_b0213*>(self->allocator->Allocate(0x50, 8, self->flags));
    if (n) {
        new (&n->key) CStrId(*key);
        new (&n->value) UnkMapValue_b0213(static_cast<UnkMapValue_b0213&&>(*value));
        n->chain = nullptr;
        n->prev = nullptr;
        n->next = nullptr;
    }
    n->chain = chain;
    *slot = n;
    if (!self->head) {
        self->head = n;
    } else if (self->tail) {
        UnkMapNode_b0213* tail = self->tail;
        n->prev = tail;
        self->tail->next = n;
    }
    self->tail = n;
    ++self->count;
}
