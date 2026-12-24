#pragma once

// Names, layouts and comments in this file: (checked #1412)

#include <new>
#include "base/global/CRntVector.h"
#include "game/UnkPoint_ovb0229.h"
#include "types.h"

// A singly linked list of 4- or 8-byte values (count at +8, head and tail at +0x10/+0x18, nodes of
// {value, next} from an allocator at +0x20 with flags at +0x28); base::UnkSList's layout.
// The list doesn't sort; the order is up to its users. Names and layouts are placeholders.
template <class T>
struct UnkSortedList_ovb0229 {
    struct Node {
        T value;
        Node* next;
    };
    u64 field_0x0;
    union {
        u32 count;
    };
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    __attribute__((always_inline)) void PushBack(const T& v) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        new (&n->value) T(v);
        n->next = nullptr;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }
};
