// Unit 88 (tools/tu_map.py): lists the paths of every resource of a given type in the resource registry's first
// set (src/base/UnkResRegistry.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkRes_l0eb984 {
    u8 pad_0x0[0x8];
    CStrId type;          // 0x8
    CFilePathStrId path;  // 0x10
};

struct UnkResNode_l0eb984 {
    u8 pad_0x0[0x8];
    UnkRes_l0eb984* resource;  // 0x8
    UnkResNode_l0eb984* next;  // 0x10
};

using UnkResSet_l0eb984 = base::global::ChainedHashSet<UnkResNode_l0eb984>;

struct UnkResRegistry_l0eb984 {
    u8 pad_0x0[0x10];
    UnkResSet_l0eb984 resources;  // 0x10
};

// A walk over the set.
struct UnkResWalk_l0eb984 {
    UnkResNode_l0eb984* node;
    const UnkResSet_l0eb984* set;
    u32 bucket;
    u32 version;

    UnkResWalk_l0eb984(UnkResNode_l0eb984* n, const UnkResSet_l0eb984* s, u32 b)
        : node(n), set(s), bucket(b), version(s->version) {}

    // Steps to the next node; there is none at the end, and a set changed since the walk began ends it.
    void Next() {
        if (set->version != version) {
            node = nullptr;
            set = nullptr;
            return;
        }
        node = node->next;
        if (!node) {
            while (!node) {
                if (++bucket >= set->buckets.count) {
                    node = nullptr;
                    break;
                }
                node = set->buckets.data[bucket];
            }
        }
    }
};

// Appends a copy of a path, growing the list like CRntVector::PushBackCopy (including its hang).
static inline void AddPath(UnkResPathVec* paths, const CFilePathStrId& path) {
    u32 n = paths->count;
    u32 new_capacity = paths->capacity;
    if (new_capacity <= n && paths->step != 0)
        new_capacity = paths->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_7100018450(paths, new_capacity);
    CFilePathStrId* slot = &paths->data[paths->count];
    base::global::StringPoolEntry* entry = path.data;
    slot->data = entry;
    if (&g_file_path_pool->empty != entry)
        ++entry->ref_count;
    ++paths->count;
}

UnkResPathVec fn_71000eb984(const UnkResRegistry_l0eb984* self, const CStrId* type) {
    u32 count = self->resources.node_count;
    UnkResPathVec paths(0xf);
    fn_7100018450(&paths, count);
    const UnkResSet_l0eb984* set = &self->resources;
    for (UnkResWalk_l0eb984 walk(set->first_node, set, set->first_bucket); walk.node; walk.Next()) {
        const UnkRes_l0eb984* resource = walk.node->resource;
        if (resource->type.data == type->data)
            AddPath(&paths, resource->path);
    }
    return paths;
}
