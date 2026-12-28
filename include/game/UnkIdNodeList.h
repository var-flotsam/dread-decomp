#pragma once

// UnkIdList: one definition for the 3 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// Pad: the bytes between the tail and the allocator.
template <class Node, u32 Pad>
struct UnkIdList {
    u32 count;
    Node* head;
    Node* tail;
    u8 unk_0x18[Pad];
    base::IAllocator* allocator;

    ~UnkIdList() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            n->id.~decltype(n->id)();
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
