#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkNodeOwner.h"
#include "types.h"

extern char g_unk_7101cb5888[];
extern char g_unk_7101cb58a8[];

// The base of UnkPoolList_7101cb5888 (vtable g_unk_7101cb58a8): a list of nodes linked at +0x8, freed through its
// allocator.
struct UnkPoolListBase_7101cb58a8 {
    char* vtable;
    u32 count;
    UnkListNode<0x8>* head;
    UnkListNode<0x8>* tail;
    u32 flags;
    base::IAllocator* allocator;
    base::IAllocator* field_0x30;

    ~UnkPoolListBase_7101cb58a8() {
        vtable = g_unk_7101cb58a8 + 0x10;
        FreeNodes();
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
    void FreeNodes() {
        for (UnkListNode<0x8>* n = head; n;) {
            UnkListNode<0x8>* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }
};

// A pool-backed list (vtable g_unk_7101cb5888), split into the two parts its destructor goes through.
// UnkParentPoolList (base/UnkParentPoolList.h) is the same layout in one part, without the destructor.
struct UnkPoolList_7101cb5888 : UnkPoolListBase_7101cb58a8 {
    base::BlockPool pool;  // 0x38

    ~UnkPoolList_7101cb5888() {
        vtable = g_unk_7101cb5888 + 0x10;
        pool.ignore_frees = true;
        FreeNodes();
        count = 0;
        __builtin_memset(&head, 0, 0x10);
        allocator = nullptr;
    }
};
static_assert(sizeof(UnkPoolList_7101cb5888) == 0x78, "UnkPoolList_7101cb5888 layout");
