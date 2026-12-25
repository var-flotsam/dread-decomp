// base::file::CFileCacheDevice unit: walks the file cache's chained hash set from its first node to the end,
// stopping once the set changes. The work done per node is compiled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/ChainedHashSet.h"
#include "types.h"

struct UnkCacheNode_l0863d0 {
    u8 pad_0x0[0x10];
    UnkCacheNode_l0863d0* next;
};

using UnkCacheSet_l0863d0 = base::global::ChainedHashSet<UnkCacheNode_l0863d0>;

struct UnkCacheCursor_l0863d0 {
    UnkCacheNode_l0863d0* node;
    UnkCacheSet_l0863d0* set;
    u32 bucket;
    u32 version;

    UnkCacheCursor_l0863d0(UnkCacheNode_l0863d0* n, UnkCacheSet_l0863d0* s, u32 b)
        : node(n), set(s), bucket(b), version(s ? s->version : 0) {}

    bool Valid() const { return set && set->version == version; }

    // Moves to the next node; a set changed since the walk began ends it.
    // CLEANUP(steering): barrier: keeps the walk's null test of a node the step already found not null
    void Next() {
        if (!Valid()) {
            node = nullptr;
            set = nullptr;
            bucket = -1;
            return;
        }
        node = node->next;
        while (!node) {
            if (++bucket >= set->buckets.count) {
                node = nullptr;
                return;
            }
            node = set->buckets.data[bucket];
        }
        // keeps the walk's own test of the node after each step
        asm("" : "+r"(node));
    }
};

// CLEANUP(steering): barrier: keeps the walk's null test of a node the step already found not null
void fn_71000863d0(UnkCacheSet_l0863d0* set) {
    UnkCacheCursor_l0863d0 cur(set->first_node, set, set->first_bucket);
    for (; cur.node; cur.Next()) {
    }
}
