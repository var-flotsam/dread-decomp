// base::file::CFileCacheDevice unit: walks the cache's chained hash set from its first node to the end,
// stopping if the set's version changes; the work done per node is compiled out. Names and layouts are placeholders.
#include "base/global/ChainedHashSet.h"
#include "types.h"

struct UnkHashNode_l0863d0 {
    u8 pad_0x0[0x10];
    UnkHashNode_l0863d0* next;
};

using UnkHashMap_l0863d0 = base::global::ChainedHashSet<UnkHashNode_l0863d0>;

struct UnkHashCursor_l0863d0 {
    UnkHashMap_l0863d0* map;
    u32 version;
    u32 bucket;
    UnkHashNode_l0863d0* node;

    explicit UnkHashCursor_l0863d0(UnkHashMap_l0863d0* set)
        : map(set), version(set ? set->version : 0), bucket(set->first_bucket), node(set->first_node) {}

    bool Valid() const { return map && map->version == version; }

    void Next() {
        node = node->next;
        if (node)
            return;
        do {
            if (++bucket >= map->buckets.count) {
                node = nullptr;
                return;
            }
            node = map->buckets.data[bucket];
        } while (!node);
    }
};

void fn_71000863d0(UnkHashMap_l0863d0* map) {
    for (UnkHashCursor_l0863d0 cur(map); cur.node && cur.Valid(); cur.Next()) {
    }
}
