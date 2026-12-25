#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "game/UnkIdToken_b0141.h"

struct UnkIdTokens_b0141 {
    char* vtable;
    u32 count;
    UnkIdToken_b0141* head;
    UnkIdToken_b0141* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;
    u32 field_0x68;
    bool field_0x6c;
};
