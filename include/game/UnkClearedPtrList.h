#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkPtrListNode.h"

// A list of pointers (vtable g_unk_7101aa9ac0) that its destructor clears. game/UnkPtrList.h is the same object
// with a constructor, and a destructor that only frees the nodes.
struct UnkClearedPtrList : base::UnkVtableList<UnkPtrListNode> {
    ~UnkClearedPtrList() {
        vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
        Clear();
    }
};
static_assert(sizeof(UnkClearedPtrList) == 0x30, "UnkClearedPtrList layout");
