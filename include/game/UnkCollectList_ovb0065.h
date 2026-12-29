#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkCollectList_ovb0065Node.h"
#include "game/UnkTU604.h"

struct UnkCollectList_ovb0065 : base::UnkVtableList<UnkCollectList_ovb0065Node> {
    using Node = UnkCollectList_ovb0065Node;

    UnkCollectList_ovb0065() {
        vtable = reinterpret_cast<char*>(g_unk_7101a32680) + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkCollectList_ovb0065() {
        vtable = reinterpret_cast<char*>(g_unk_7101a32680) + 0x10;
        Node* n = head;
        if (!n)
            return;
        base::IAllocator* a = allocator;
        while (n) {
            Node* next = n->next;
            a->Free(n);
            n = next;
        }
    }
};
