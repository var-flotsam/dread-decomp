#pragma once

#include "base/UnkListedPath.h"
#include "base/UnkVtableList.h"
#include "game/UnkTU63.h"
#include "types.h"

// A list of path ids (its destructor is fn_7100087cf8; src/game/UnkResourceGroup.cpp has the same).
struct UnkFilePathList_71000839a0 : base::UnkVtableList<UnkListedPath> {
    UnkFilePathList_71000839a0() {
        vtable = &g_unk_7101a1b030[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFilePathList_71000839a0() {
        vtable = &g_unk_7101a1b030[2];
        for (UnkListedPath* n = head; n;) {
            UnkListedPath* next = n->next;
            n->id.~UnkStrIdMemberOf();
            allocator->vf_0x48(n);
            n = next;
        }
    }
};
