#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

template <class Node>
struct UnkNodeList_7100515cc8 {
    u32 field_0x0;
    u8 pad_0x4[4];
    Node* head;
    Node* field_0x10;
    base::IAllocator* allocator;

    // `ends` is &head, passed in so a caller can pin its address.
    void Clear(Node** ends) {
        for (Node* node = ends[0]; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
        field_0x0 = 0;
        ends[0] = nullptr;
        ends[1] = nullptr;
    }
    void Clear() { Clear(&head); }
};
