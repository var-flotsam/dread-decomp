#pragma once

// UnkFilePathList_b0248: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/UnkListedPath_b0248.h"
#include "game/UnkTU63.h"
#include "types.h"

struct UnkFilePathList_b0248 : base::UnkVtableList<UnkListedPath_b0248> {
    UnkFilePathList_b0248() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList_b0248() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath_b0248* n = head; n;) {
            UnkListedPath_b0248* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->Free(n);
            n = next;
        }
    }
};
