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
// The member names are inferred from those uses; what the 0x48 bytes after the allocator hold is not known.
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
    IAllocator* allocator;  // 0x20
    u8 field_0x28[0x48];
};
static_assert(sizeof(CPooledList<void*>) == 0x70, "CPooledList layout");

}  // namespace base::global
