#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/CAttack.h"
#include "game/UnkQueryNode_l696088.h"

// The list at +0x28 of the query fn_71002c6f80 builds: its nodes are freed through the allocator.
struct UnkQueryNodeList : base::UnkVtableList<void> {  // vtable g_unk_7101a21540
    ~UnkQueryNodeList() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l696088* n = static_cast<UnkQueryNode_l696088*>(head);
        while (n) {
            UnkQueryNode_l696088* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
