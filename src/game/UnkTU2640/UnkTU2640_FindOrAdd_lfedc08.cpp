// Unit 2640: the record kept under a string id in a dictionary, added when there is none: an empty record
// is built, moved into the dictionary and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkElem78.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

// The record's string id: built as an empty CStrId is, and moved leaving the empty id.
struct UnkRecordId_lfedc08 : base::global::StrIdBase {
    UnkRecordId_lfedc08() : StrIdBase(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    UnkRecordId_lfedc08(UnkRecordId_lfedc08&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkRecordId_lfedc08() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

struct UnkRecordItems_lfedc08 : UnkElemArray<UnkElem78> {
    UnkRecordItems_lfedc08() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    UnkRecordItems_lfedc08(UnkRecordItems_lfedc08&& other) {
        data = other.data;
        count = other.count;
        capacity = other.capacity;
        step = other.step;
        field_0x14 = other.field_0x14;
        flags = other.flags;
        allocator = other.allocator;
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkRecordItems_lfedc08() { fn_7100ffaa88(this); }
};

// A string id and an array of 0x78-byte elements.
struct UnkRecord_lfedc08 {
    UnkRecordId_lfedc08 id;
    UnkRecordItems_lfedc08 items;  // 0x8
};
static_assert(sizeof(UnkRecord_lfedc08) == 0x30);

using UnkRecordMap_lfedc08 = base::global::CRntDictionary<CStrId, UnkRecord_lfedc08>;

struct UnkRecordOwner_lfedc08 {
    u8 pad_0x0[0x8];
    UnkRecordMap_lfedc08 records;  // 0x8
};

UnkRecord_lfedc08& fn_7100fedc08(UnkRecordOwner_lfedc08* self, const CStrId& key) {
    UnkRecordMap_lfedc08& map = self->records;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkRecord_lfedc08& record = map.Insert(key, UnkRecord_lfedc08())->value;
    reinterpret_cast<CStrId&>(record.id) = key;
    return record;
}
