// base::file::CFileCacheDevice unit: clears the file cache's chained hash set: first every entry's owned
// value is destroyed, then the nodes are freed and the buckets emptied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashMap.h"
#include "base/file/CFileCacheDevice.h"
#include "base/global/ChainedHashSet.h"
#include "types.h"

struct UnkCacheValue_l085d8c {
    virtual void vf_0x0();
    virtual void Delete();
};

struct UnkCacheNode_l085d8c {
    u8 pad_0x0[8];
    UnkCacheValue_l085d8c* value;
    UnkCacheNode_l085d8c* next;
};

using UnkCacheSet_l085d8c = base::global::ChainedHashSet<UnkCacheNode_l085d8c>;

struct UnkCacheCursor_l085d8c {
    UnkCacheNode_l085d8c* node;
    UnkCacheSet_l085d8c* set;
    u32 bucket;
    u32 version;
    UnkCacheCursor_l085d8c(UnkCacheNode_l085d8c* n, UnkCacheSet_l085d8c* s, u32 b)
        : node(n), set(s), bucket(b), version(s ? s->version : 0) {}
    bool Valid() const { return set && set->version == version; }
    // Moves to the next node; a set changed since the walk began ends it.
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
    }
};

struct UnkTag_l085d8c;
template <> struct base::UnkChainedSetTraits<UnkTag_l085d8c> {
    static char** bucket(char* self, u32 i) { return fn_7100086810(self, i); }
};
struct UnkTrivialKey_l085d8c {};

void fn_7100085d8c(void* member) {
    auto* set = static_cast<UnkCacheSet_l085d8c*>(member);
    UnkCacheCursor_l085d8c cur(set->first_node, set, set->first_bucket);
    for (; cur.node; cur.Next()) {
        if (cur.node->value) {
            cur.node->value->Delete();
            cur.node->value = nullptr;
        }
    }
    base::refl_ChainedSetClear<UnkTag_l085d8c, UnkTrivialKey_l085d8c, 0x10>(reinterpret_cast<char*>(set));
}
