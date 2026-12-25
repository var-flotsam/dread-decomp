// Unit 1115 (tools/tu_map.py): files a list of object ids under a key. The objects get the key, the key
// gets a record if it has none, and the list is appended to the record unless an equal one is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkInnerVec.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

void fn_710056041c(UnkOuterVec* self, const UnkInnerVec* value);

// One list of ids in a record.
struct UnkIdList_l6f9c98 {
    CRntVector<s32> ids;

    ~UnkIdList_l6f9c98() { ids.Free(); }
    bool Equals(const CRntVector<s32>& other) const {
        if (ids.count != other.count)
            return false;
        for (u32 i = 0; i < ids.count; ++i) {
            if (ids.data[i] != other.data[i])
                return false;
        }
        return true;
    }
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

// Whether the record holds a list equal to ids.
inline bool HasList(const UnkRecord_l6f9c98* record, const CRntVector<s32>& ids) {
    for (u32 i = 0; i < record->lists.count; ++i) {
        if (record->lists.data[i].Equals(ids))
            return true;
    }
    return false;
}

void fn_71006f9c98(UnkLuaDoorObj* registry, s32 id_key, CRntVector<s32>* ids) {
    auto* self = reinterpret_cast<UnkRegistry_l6f9c98*>(registry);
    const u32 key = id_key;
    if (key == g_unk_7101a6b7f0 || ids->count == 0)
        return;

    for (const s32 *id = ids->data, *end = id + ids->count; id != end; ++id) {
        u32 object_id = *id;
        UnkObj_l6f9c98** obj = self->index.Find(object_id);
        if (obj != self->index.End())
            (*obj)->field_0xc = key;
    }

    auto& records = self->records;
    if (records.Find(key) == records.End()) {
        UnkRecord_l6f9c98 record;
        if (records.count == records.capacity)
            fn_71006fb648(reinterpret_cast<UnkEntryPairArray_l6fb648*>(&records), records.step + records.count);
        records.keys[records.count] = key;
        UnkRecord_l6f9c98* slot = &records.values[records.count];
        CopyConstructNestedRntVector(reinterpret_cast<UnkOuterVec*>(&slot->lists),
                                     reinterpret_cast<const UnkOuterVec*>(&record.lists));
        slot->field_0x28 = record.field_0x28;
        ++records.count;
        self->keys.PushBack(key);
    }

    if (!HasList(records.Find(key), *ids))
        fn_710056041c(reinterpret_cast<UnkOuterVec*>(&records.Find(key)->lists),
                  reinterpret_cast<const UnkInnerVec*>(ids));
}
