// navmesh::CDynamicSmartLinkGroup's unit (tools/tu_map.py unit 351): the setters (slots 0x140 and
// 0x148) of a reflected map from u32 keys to entries of a file-path id and a counted resource
// reference. The entry under the key (found or added by fn_7100268c64) is copy-assigned
// (fn_7100267cfc) or move-assigned (fn_7100267dcc, the reference still copied) member by member,
// as CBlendSpaceResource's map (src/base/animation/CBlendSpaceResource/CBlendSpaceResource_MapSet_b49.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// The moved-from id is cleared through a union, so the pool is reloaded after the store.
union UnkSmartLinkIdSlot_b49a1 {
    StringPoolEntry* p;
};

struct UnkSmartLinkPathId_b49a1 {
    StringPoolEntry* data;

    UnkSmartLinkPathId_b49a1& operator=(const UnkSmartLinkPathId_b49a1& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }

    UnkSmartLinkPathId_b49a1& operator=(UnkSmartLinkPathId_b49a1&& other) {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
        reinterpret_cast<UnkSmartLinkIdSlot_b49a1*>(&data)->p = other.data;
        other.data = &g_file_path_pool->empty;
        return *this;
    }
};

// A counted reference whose assignment reads the source pointer first.
struct UnkSmartLinkRef_b49a1 {
    base::core::CAsset* ptr;

    UnkSmartLinkRef_b49a1& operator=(const UnkSmartLinkRef_b49a1& other) {
        base::core::CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
};

struct UnkSmartLinkEntry_b49a1 {
    UnkSmartLinkPathId_b49a1 path;
    UnkSmartLinkRef_b49a1 resource;
};

struct UnkSmartLinkMap_b49a1;
UnkSmartLinkEntry_b49a1* fn_7100268c64(UnkSmartLinkMap_b49a1* self, u32 key);  // find or add

void fn_7100267cfc(UnkSmartLinkMap_b49a1* self, const u32* key, const UnkSmartLinkEntry_b49a1* value) {
    *fn_7100268c64(self, *key) = *value;
}

void fn_7100267dcc(UnkSmartLinkMap_b49a1* self, const u32* key, UnkSmartLinkEntry_b49a1* value) {
    *fn_7100268c64(self, *key) = static_cast<UnkSmartLinkEntry_b49a1&&>(*value);
}
