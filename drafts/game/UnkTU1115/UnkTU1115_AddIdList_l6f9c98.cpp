// Unit 1115 (tools/tu_map.py): files a list of object ids under a key. The objects get the key, the key
// gets a record if it has none, and the list is appended to the record unless an equal one is there.
// Names and layouts are placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkInnerVec.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

typedef CRntVector<UnkInnerVec> UnkOuterVec;
void CopyConstructNestedRntVector(UnkOuterVec* self, const UnkOuterVec* other);
void fn_710056041c(UnkOuterVec* self, const UnkInnerVec* value);

struct UnkEntry_l6fb648;
void fn_71006fb648(CRntSmallDictionary<u32, UnkEntry_l6fb648>* self, u32 capacity);

// One list of ids in a record.
struct UnkIdList_l6f9c98 {
    CRntVector<u32> ids;

    ~UnkIdList_l6f9c98() { ids.Free(); }
};
static_assert(sizeof(UnkIdList_l6f9c98) == 0x28, "");

// A record: the id lists filed under one key.
struct UnkRecord_l6f9c98 {
    CRntVector<UnkIdList_l6f9c98> lists;
    u32 field_0x28;

    UnkRecord_l6f9c98() : lists(0xf), field_0x28(1) {}
    ~UnkRecord_l6f9c98() { lists.Free(); }
};
static_assert(sizeof(UnkRecord_l6f9c98) == 0x30, "");

struct UnkObj_l6f9c98 {
    u8 pad_0x0[0xc];
    u32 field_0xc;  // the key the object is filed under
};

struct UnkRegistry_l6f9c98 {
    u8 pad_0x0[0x18];
    CRntSmallDictionary<u32, UnkRecord_l6f9c98> records;  // 0x18
    CRntSmallDictionary<u32, UnkObj_l6f9c98*> index;      // 0x40
    u8 pad_0x68[0x30];
    CRntVector<u32> keys;  // 0x98
};
static_assert(__builtin_offsetof(UnkRegistry_l6f9c98, keys) == 0x98, "layout");

// The record under key (the one past the end when there is none).
inline UnkRecord_l6f9c98& RecordAt(CRntSmallDictionary<u32, UnkRecord_l6f9c98>& records, u32 key) {
    u32 i = 0;
    for (; i < records.count; ++i) {
        if (records.keys[i] == key)
            break;
    }
    return records.values[i];
}

// Whether the record holds a list equal to ids.
inline bool HasList(const UnkRecord_l6f9c98* record, const CRntVector<u32>& ids) {
    for (u32 i = 0; i < record->lists.count; ++i) {
        if (ids == record->lists.data[i].ids)
            return true;
    }
    return false;
}

void fn_71006f9c98(UnkRegistry_l6f9c98* self, u32 key, const CRntVector<u32>* ids) {
    if (key == g_unk_7101a6b7f0 || ids->count == 0)
        return;

    for (const u32 *id = ids->data, *end = id + ids->count; id != end; ++id) {
        u32 object_id = *id;
        UnkObj_l6f9c98** obj = self->index.Find(object_id);
        if (obj != self->index.End())
            (*obj)->field_0xc = key;
    }

    if (self->records.Find(key) == self->records.End()) {
        UnkRecord_l6f9c98 record;
        CRntSmallDictionary<u32, UnkRecord_l6f9c98>& records = self->records;
        if (records.count == records.capacity)
            fn_71006fb648(reinterpret_cast<CRntSmallDictionary<u32, UnkEntry_l6fb648>*>(&records),
                          records.count + records.step);
        records.keys[records.count] = key;
        UnkRecord_l6f9c98* slot = &records.values[records.count];
        CopyConstructNestedRntVector(reinterpret_cast<UnkOuterVec*>(&slot->lists),
                                     reinterpret_cast<const UnkOuterVec*>(&record.lists));
        slot->field_0x28 = record.field_0x28;
        ++records.count;
        self->keys.PushBack(key);
    }

    if (!HasList(self->records.Find(key), *ids))
        fn_710056041c(reinterpret_cast<UnkOuterVec*>(&RecordAt(self->records, key).lists),
                  reinterpret_cast<const UnkInnerVec*>(ids));
}
