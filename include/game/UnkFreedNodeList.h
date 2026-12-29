#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "base/UnkVtableList.h"
#include "game/CAttack.h"

// A list of nodes (link at +8) freed through the allocator (vtable g_unk_7101a21540).
struct UnkFreedNodeList : base::UnkVtableList<void> {
    ~UnkFreedNodeList() {
        vtable = g_unk_7101a21540 + 0x10;
        auto* n = static_cast<UnkListNode<8>*>(head);
        while (n) {
            UnkListNode<8>* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
