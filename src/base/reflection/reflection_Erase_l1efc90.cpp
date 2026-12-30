// Unit base::reflection: erases a key from a chained hash map that also keeps a doubly linked list of its
// nodes, frees the node through its allocator (vtable slot 0x48), and returns the node that followed it in the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CName.h"
#include "base/global/CRntDictionary.h"
#include "types.h"

using Map = base::global::CRntDictionary<base::global::CName, const void*>;
using Node = Map::TNode;

static Node* Erase(Map* self, const u64* keyPtr) {
    u64 key = *keyPtr;
    u32 b = ((u32)(key >> 32) ^ (u32)key) % self->buckets.capacity;
    if (self->buckets.count <= b)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    Node** slot = self->buckets.data + b;
    Node* n = *slot;
    if (!n)
        return nullptr;
    Node* before = nullptr;
    if (n->key.hash != key) {
        do {
            before = n;
            n = n->bucket_next;
            if (!n)
                return nullptr;
        } while (n->key.hash != key);
    }
    *(before ? &before->bucket_next : slot) = n->bucket_next;
    if (self->first == n)
        self->first = n->Next();
    if (self->last == n)
        self->last = n->Prev();
    if (n->Prev())
        n->Prev()->Next() = n->Next();
    Node* result = nullptr;
    if (n->Next()) {
        n->Next()->Prev() = n->Prev();
        result = n->Next();
    }
    self->allocator->Free(n);
    --self->count;
    return result;
}

// The unit's callers name the map by their own layout of it (reflection_Unregister_ovb0108.cpp).
struct UnkRegMap_ovb0108;

void* fn_71001efc90(UnkRegMap_ovb0108* map, const u64* key) {
    return Erase(reinterpret_cast<Map*>(map), key);
}
