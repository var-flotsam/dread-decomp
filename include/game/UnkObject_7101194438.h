#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHashNode_7101194438 {
    u8 pad_0x0[0x10];
    UnkHashNode_7101194438* next;
};

// The actor definition factory (g_unk_71726a0220): the chained hash map at its +0x10, with the first used bucket and
// its first node. UnkActorDefFactory (src/game/UnkActorDefFactory.cpp) is the whole object; UnkPooledCache_b0246
// (src/game/UnkTU2729/UnkTU2729_Map_ovb0246.cpp) is another view.
struct UnkObject_7101194438 {
    u8 pad_0x0[0x10];
    UnkHashNode_7101194438** buckets;
    u32 bucketCount;
    u8 pad_0x1c[0x38 - 0x1c];
    u32 bucket;
    UnkHashNode_7101194438* node;
};

struct UnkHashCursor_7101194438 {
    UnkObject_7101194438* object;
    u32 bucket;
    UnkHashNode_7101194438* node;
    void Next() {
        node = node->next;
        if (node)
            return;
        do {
            if (++bucket >= object->bucketCount) {
                node = nullptr;
                return;
            }
            node = object->buckets[bucket];
        } while (!node);
    }
};
