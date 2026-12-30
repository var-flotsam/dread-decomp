// Unit 204 (tools/tu_map.py, no reliable name): erasure from a chained hash map keyed by string id
// (the layout of src/base/UnkUnit122/UnkChainedMapErase_b54.cpp with the list ends the other way
// round): the node is unlinked from its bucket and from the list of all nodes, its id released and the
// node freed; returns the node that followed it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkSndNode_l102a40.h"
#include "types.h"

using base::global::CStrId;

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkIdMap_b0261 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    UnkSndNode_l102a40<CStrId>** buckets;  // 0x10
    u32 bucket_count;                      // 0x18
    u32 bucket_capacity;                   // 0x1c
    u8 pad_0x20[0x18];
    UnkSndNode_l102a40<CStrId>* tail;  // 0x38
    UnkSndNode_l102a40<CStrId>* head;  // 0x40

    UnkSndNode_l102a40<CStrId>** At(u32 i) {
        if (!(i < bucket_count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return &buckets[i];
    }
};

UnkSndNode_l102a40<CStrId>* fn_710016a024(UnkIdMap_b0261* self, const CStrId* key) {
    const u32* h = reinterpret_cast<const u32*>(&key->data->string.key);
    UnkSndNode_l102a40<CStrId>** bucket = self->At((h[0] ^ h[1]) % self->bucket_capacity);
    UnkSndNode_l102a40<CStrId>* n = *bucket;
    if (!n)
        return nullptr;
    UnkSndNode_l102a40<CStrId>* before = nullptr;
    while (n->key.data != key->data) {
        before = n;
        n = n->chain;
        if (!n)
            return nullptr;
    }
    asm("" : "+r"(before));  // keeps &before->chain out of the search loop
    *(before ? &before->chain : bucket) = n->chain;
    if (self->head == n)
        self->head = n->next;
    if (self->tail == n)
        self->tail = n->prev;
    if (n->Prev())
        n->Prev()->next = n->next;
    UnkSndNode_l102a40<CStrId>* r = nullptr;
    if (n->next) {
        n->next->Prev() = n->Prev();
        r = n->next;
    }
    n->key.Reset();
    self->allocator->Free(n);
    --self->count;
    return r;
}
