// Unit 2604 of tools/tu_map.py: the record kept under a string id in an owner's dictionary, added when there
// is none: an empty record is built, moved in and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

// A record's name: a string id that can be moved out of (the source keeps the empty id).
struct UnkRecordName_lf8eb50 {
    StringPoolEntry* data;

    UnkRecordName_lf8eb50() {}
    void SetEmpty() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    UnkRecordName_lf8eb50(UnkRecordName_lf8eb50&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkRecordName_lf8eb50() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    UnkRecordName_lf8eb50& operator=(const CStrId& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_string_pool;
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
};

struct UnkRecord_lf8eb50 {
    UnkRecordName_lf8eb50 name;  // 0x0
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;

    UnkRecord_lf8eb50() : field_0x8(0), field_0x10(0), field_0x18(0) { name.SetEmpty(); }
    UnkRecord_lf8eb50(UnkRecord_lf8eb50&& other) = default;
};
static_assert(sizeof(UnkRecord_lf8eb50) == 0x20);

using UnkRecordMap_lf8eb50 = base::global::CRntDictionary<CStrId, UnkRecord_lf8eb50>;

struct UnkRecordOwner_lf8eb50 {
    u8 pad_0x0[0x30];
    UnkRecordMap_lf8eb50 records;  // 0x30
};

UnkRecord_lf8eb50& fn_7100f8eb50(UnkRecordOwner_lf8eb50* self, const CStrId& key) {
    UnkRecordMap_lf8eb50& map = self->records;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkRecord_lf8eb50& record = map.Insert(key, UnkRecord_lf8eb50())->value;
    record.name = key;
    return record;
}
