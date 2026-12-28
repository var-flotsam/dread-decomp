// Unit 2640: builds an id map whose values are named maps from another: the empty id and an 11-bucket map,
// then the other's id taken over and each of its entries inserted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkIdMap_b0213.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

// An empty string id: the default constructor, inlined.
static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// Sets the bucket count, clearing new buckets.
static inline void ResizeBuckets(CRntVector<UnkNamedMapNode_b0213*>& buckets, u32 n) {
    if (buckets.count < n) {
        if (buckets.capacity < n) {
            auto** data = static_cast<UnkNamedMapNode_b0213**>(
                buckets.allocator->Allocate((u64)n * sizeof(UnkNamedMapNode_b0213*), 8, buckets.flags));
            if (buckets.data) {
                __builtin_memcpy(data, buckets.data, (u64)buckets.count * sizeof(UnkNamedMapNode_b0213*));
                buckets.allocator->Free(buckets.data);
            }
            buckets.capacity = n;
            buckets.data = data;
        }
        __builtin_memset(&buckets.data[buckets.count], 0, (u64)(n - buckets.count) * sizeof(UnkNamedMapNode_b0213*));
        buckets.count = n;
    } else if (n < buckets.count) {
        buckets.count = n;
    }
}

static inline void ConstructEmpty(UnkNamedMap_b0213* self) {
    InitEmptyStrId(&self->id);
    self->allocator = GetDefaultAllocator();
    self->flags = 0xe;
    self->count = 0;
    new (&self->buckets) CRntVector<UnkNamedMapNode_b0213*>(0xe);
    self->tail = nullptr;
    self->head = nullptr;
    ResizeBuckets(self->buckets, 11);
}

void fn_7100fee558(UnkNamedMap_b0213* self, UnkNamedMap_b0213* other) {
    ConstructEmpty(self);
    self->id.ReleaseAndTake(other->id);
    for (const UnkNamedMapNode_b0213* node = other->head; node; node = node->next)
        self->Insert(node->key, node->value);
}
