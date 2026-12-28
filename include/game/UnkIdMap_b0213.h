#pragma once

// Unit 2640's id maps (tools/tu_map.py unit 2640): a string id in front of a dictionary keyed by string ids,
// 0x50 bytes. The dictionary has base::global::CRntDictionary's layout (base/global/CRntDictionary.h): its
// allocator, flags and count, the buckets, then the list's two ends; its nodes are a key, a value, the list
// links and the next node of the key's bucket. One map's values are themselves id maps, so the same layout
// serves the outer maps and their values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2640.h"
#include "types.h"

// A node: the key, the value, the list's next and previous nodes, the next node of the same bucket.
template <class Value>
struct UnkIdMapNodeOf_b0213 {
    base::global::CStrId key;
    Value value;
    UnkIdMapNodeOf_b0213* next;
    UnkIdMapNodeOf_b0213* prev;
    UnkIdMapNodeOf_b0213* chain;
};

// The id map, a dictionary of Node nodes. A value is copied into a new node by CopyConstruct, an overload
// for each value type (below).
template <class Node>
struct UnkIdMapOf_b0213 {
    base::global::CStrId id;
    base::IAllocator* allocator;  // 0x8
    u32 flags;
    u32 count;
    base::global::CRntVector<Node*> buckets;  // 0x18
    Node* tail;  // 0x40
    Node* head;  // 0x48

    // Adds a node holding copies of key and value at the front of the key's bucket and at the end of the
    // list. With no buckets there is no bucket, and it is read all the same.
    template <class Value>
    void Insert(const base::global::CStrId& key, const Value& value) {
        Node** slot = nullptr;
        if (buckets.count) {
            u32 i = key.Hash() % buckets.capacity;
            slot = &buckets.data[i];
        }
        Node* chain = *slot;
        auto* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (n) {
            new (&n->key) base::global::CStrId(key);
            CopyConstruct(&n->value, value);
            n->chain = nullptr;
            n->prev = nullptr;
            n->next = nullptr;
        }
        n->chain = chain;
        *slot = n;
        if (!head) {
            head = n;
        } else if (tail) {
            n->prev = tail;
            tail->next = n;
        }
        tail = n;
        ++count;
    }
};

// The inner maps' nodes (src/game/UnkTU2640/UnkTU2640_Paths_ovb0213.cpp, src/game/UnkTU2640/UnkTU2640_Records_ovb0214.cpp).
struct UnkIdArrayNode_b0213;
struct UnkMapNode_ovb0214;

// An id map of id-array records, copied by fn_7100fed7b0; the values of fn_7100fee85c's map.
using UnkIdMapValue_b0213 = UnkIdMapOf_b0213<UnkIdArrayNode_b0213>;
using UnkIdMapNode_b0213 = UnkIdMapNodeOf_b0213<UnkIdMapValue_b0213>;
using UnkIdMap_b0213 = UnkIdMapOf_b0213<UnkIdMapNode_b0213>;

// An id map of the records fn_7101005fcc inserts, copied by fn_7100fed9dc; the values of fn_7100fee9f0's map.
using UnkNamedMapValue_b0213 = UnkIdMapOf_b0213<UnkMapNode_ovb0214>;
using UnkNamedMapNode_b0213 = UnkIdMapNodeOf_b0213<UnkNamedMapValue_b0213>;
using UnkNamedMap_b0213 = UnkIdMapOf_b0213<UnkNamedMapNode_b0213>;

// Constructs an empty id map of id-array records (src/game/UnkTU2640/UnkTU2640_Paths_ovb0213.cpp).
void fn_7100feee0c(UnkIdMapValue_b0213* self);
// Move construction of a map of named maps (src/game/UnkTU2640/UnkTU2640_TakeNamedMaps_lfee558.cpp).
void fn_7100fee558(UnkNamedMap_b0213* self, UnkNamedMap_b0213* other);

static_assert(sizeof(UnkIdMapValue_b0213) == 0x50, "UnkIdMapValue_b0213 layout");
static_assert(sizeof(UnkIdMapNode_b0213) == 0x70, "UnkIdMapNode_b0213 layout");
static_assert(__builtin_offsetof(UnkIdMapNode_b0213, next) == 0x58, "UnkIdMapNode_b0213 layout");
static_assert(sizeof(UnkNamedMapNode_b0213) == 0x70, "UnkNamedMapNode_b0213 layout");

inline void CopyConstruct(UnkIdMapValue_b0213* dst, const UnkIdMapValue_b0213& src) {
    fn_7100fed7b0(dst, &src);
}

inline void CopyConstruct(UnkNamedMapValue_b0213* dst, const UnkNamedMapValue_b0213& src) {
    fn_7100fed9dc(dst, &src);
}
