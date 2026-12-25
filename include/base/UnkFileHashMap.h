#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkDestructors.h"

struct UnkFileHashNode {
    base::UnkStrIdMemberOf<g_file_path_pool> key;
    u8 unk_0x8[0x8];
    // Union members: the original reloads them after each link store.
    union {
        UnkFileHashNode* next;  // list order
    };
    union {
        UnkFileHashNode* prev;
    };
    UnkFileHashNode* chain;  // bucket chain
};

struct UnkFileHashMap {
    base::IAllocator* allocator;
    u32 field_0x8;
    u32 count;
    UnkFileHashNode** buckets;
    u32 field_0x18;
    u32 bucket_count;
    u8 unk_0x20[0x18];
    UnkFileHashNode* tail;
    UnkFileHashNode* head;
};
