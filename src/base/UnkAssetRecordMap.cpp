// The records of base::core::CAsset's unit (tools/tu_map.py unit 24): a map of string ids to
// 0x80-byte records, each holding two maps of ids to id pairs, an array of file-path ids and a
// file-path id. src/base/core/CAsset/fn_7100018558.cpp assigns such maps and names the types; this file
// holds the record's destructor (fn_7100017ce8); the map's reserve (fn_7100017948) is a draft
// (drafts/base/core/CAsset/fn_7100017948.cpp).

#include <new>

#include "base/UnkAssetKeyedMap.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

// String ids released in two steps: the record map's keys (default pool), and the keys of the
// record's two maps and its paths (file-path pool). The two maps hold base/UnkStrIdPathPair.h's
// pairs.
using UnkAssetStrId = base::UnkStrIdMember;
using UnkAssetPathId = base::UnkStrIdMemberOf<g_file_path_pool>;

// An array of file-path ids (base::global::CRntVector's layout), freed with its elements.
struct UnkAssetPathIdVector {
    UnkAssetPathId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkAssetPathIdVector(UnkAssetPathIdVector&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkAssetPathIdVector() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                data[i].~UnkAssetPathId();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkRecord80 {
    UnkAssetKeyedMap<UnkStrIdPathPair, UnkAssetPathId> field_0x0;
    UnkAssetKeyedMap<UnkStrIdPathPair, UnkAssetPathId> field_0x28;
    UnkAssetPathIdVector field_0x50;
    UnkAssetPathId field_0x78;

    UnkRecord80(UnkRecord80&& other) = default;
    // Inlined into fn_7100017ce8 only.
    __attribute__((always_inline)) ~UnkRecord80() {}
};
static_assert(sizeof(UnkRecord80) == 0x80, "UnkRecord80 layout");

// The map of string ids to records (fn_7100018558.cpp's UnkIdMap<UnkRecord80>).
template <class V>
struct UnkIdMap {
    V* values;
    UnkAssetStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};

// The record's destructor.
// NON_MATCHING(minor): in the loops over the two maps' id pairs the counter and the byte offset
// are incremented in the other order (two independent adds swapped).
void fn_7100017ce8(UnkRecord80* record) {
    record->~UnkRecord80();
}
