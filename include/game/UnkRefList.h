#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRef_011a78a8.h"
#include "types.h"

template <class Node, u32 Pad>
struct UnkRefList {
    u32 count;
    Node* head;
    Node* tail;
    u8 unk_0x18[Pad];
    base::IAllocator* allocator;

    ~UnkRefList() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            n->ref.~UnkRef_011a78a8();
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
