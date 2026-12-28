#pragma once

// base::global::CPooledList<T>, the name reflection gives the collection (GUI::CDisplayObjectContainer's
// lstChildren is a CPooledList<GUI::CDisplayObject*>): a singly linked list of T whose nodes come from an
// allocator. 0x70 bytes, the size the collection type's descriptor gives (src/reflection_types/, the
// description of CPooledList<GUI::CDisplayObject*>), which is also where lstChildren (+0x1c0) ends its class
// (0x230). What the descriptor's slots for that instance show:
//   - destroy (fn_71011d2fd4) calls the first function of the list's own virtual table on it: the list is
//     polymorphic, its destructor first;
//   - count (fn_71011d2a6c) returns the word at +0x8;
//   - at and find (fn_71011d2cf0, fn_71011d2d20) start at the node at +0x10 and step to the node at +0x8 of
//     each node, returning the node, whose element is at its start;
//   - clear (fn_71011d2a74, matched in src/game_s1/fn_7100219134.cpp) frees every node through the allocator
//     at +0x20 and zeroes the count, the first node and the node at +0x18.
// The bytes after the allocator are the list's node pool, as the constructor of the container's list
// (fn_71011d8d78, which GUI::CDisplayObjectContainer's constructor fn_71011d8d24 calls with 0x80 nodes and
// flags 0x13) and the container's destructor (fn_71011d8e90) show:
//   - the constructor stores its fourth argument at +0x28 and passes it as the flags of the parent
//     allocator's Allocate (slot 0x40) when it takes the pool's buffer;
//   - it builds a base::BlockPool at +0x30 (the pool's table at +0x30, its parent at +0x38, its free list
//     at +0x40 built by BlockFreeList_Construct, fn_710008377c, and set up by BlockFreeList_Init,
//     fn_710008378c, its count at +0x68 and its flag at +0x6c), sizes it for the nodes, and then points the
//     allocator at +0x20 at it;
//   - the destructor sets the pool's flag (+0x6c, ignore_frees) before freeing the nodes, and frees the
//     buffer through the pool's parent (+0x38).
// The layout is base/UnkCloneHelpers.h's UnkPoolList. The member names are inferred from those uses.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockPool.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

template <class T>
class CPooledList {
public:
    // A node of the list: the element, then the next node.
    struct Node {
        T value;
        Node* next;
    };

    virtual ~CPooledList();

    u32 count;              // 0x8
    Node* head;             // 0x10
    Node* tail;             // 0x18
    IAllocator* allocator;  // 0x20: the pool below, once the constructor has set it up
    u32 flags;              // 0x28: the allocation flags the pool's buffer is taken with
    base::BlockPool pool;   // 0x30: where the nodes come from
};
static_assert(sizeof(CPooledList<void*>) == 0x70, "CPooledList layout");

}  // namespace base::global
