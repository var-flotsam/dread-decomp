#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkListedPath.h"
#include "base/UnkVtableList.h"
#include "game/UnkTU63.h"
#include "types.h"

// A list of path ids behind a vtable pointer (g_unk_7101a1b030; its destructor is fn_7100087cf8): what the
// pack manager lists a folder's files into (fn_7100089eec, fn_710008c3bc). Name and layout are placeholders.
struct UnkFilePathList : base::UnkVtableList<UnkListedPath> {
    UnkFilePathList() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath* n = head; n;) {
            UnkListedPath* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->Free(n);
            n = next;
        }
    }
};
