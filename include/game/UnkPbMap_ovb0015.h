#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPbCounted_ovb0015.h"
#include "game/UnkPbNode_ovb0015.h"
#include "types.h"

// The chained hash map (the layout of base/UnkHashMap.h's): 11 buckets to start with.
struct UnkPbMap_ovb0015 {
    base::IAllocator* allocator;  // 0x0: the nodes'
    u32 field_0x8;
    u32 count;                     // 0xc
    base::global::CRntVector<void*> buckets;  // 0x10
    UnkPbNode_ovb0015* last;      // 0x38
    UnkPbNode_ovb0015* first;       // 0x40: where the walk starts

    UnkPbMap_ovb0015()
        : allocator(GetDefaultAllocator()), field_0x8(5), count(0), buckets(5), last(nullptr), first(nullptr) {
        buckets.Resize(11);
    }

    // Drops every node's object, frees the nodes and empties the buckets (keeping them).
    void Clear() {
        if (count) {
            UnkPbNode_ovb0015* node = first;
            while (node) {
                UnkPbNode_ovb0015* next = node->next;
                if (UnkPbCounted_ovb0015* o = node->object) {
                    if (--o->ref_count == 0)
                        o->Release();
                }
                allocator->Free(node);
                node = next;
            }
            __builtin_memset(buckets.data, 0, buckets.capacity * u64(8));
            count = 0;
            last = nullptr;
            first = nullptr;
        }
    }
};
static_assert(sizeof(UnkPbMap_ovb0015) == 0x48, "UnkPbMap_ovb0015 layout");
