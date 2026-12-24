// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// base::LinkedList<T> (inferred name; no reflection type, RTTI or string names it): a singly linked list whose nodes come
// from its allocator, 0x30 bytes. GUI::CLabel keeps its pages in one and each page its lines (game/GUI/LabelPages.h), and
// GUI::CScene3D its props (game/GUI/SceneProps.h). Each kind of element has a virtual table of its own (0x7101cb65f8,
// 0x7101cb65d8 and 0x7101a9ebc8) that holds the two destructors; they free the nodes and leave the elements alone.
#include "types.h"

namespace base {

struct IAllocator;

template <class T>
struct LinkedList {
    struct Node {
        T value;
        Node* next;
    };

    virtual ~LinkedList();

    u32 count;              // 0x8
    Node* first;            // 0x10
    Node* last;             // 0x18
    IAllocator* allocator;  // 0x20
    u32 allocation_flags;   // 0x28: what the nodes are allocated with
};

}  // namespace base
