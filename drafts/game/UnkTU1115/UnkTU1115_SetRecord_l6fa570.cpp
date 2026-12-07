// Unit 1115: sets the value of a registry's record under a key, adding an empty record (and the key to
// the registry's key list) when there is none; the invalid key is ignored. Names and layouts are
// placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkInnerVec.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

typedef base::global::CRntVector<UnkInnerVec> UnkOuterVec;
void CopyConstructNestedRntVector(UnkOuterVec* self, const UnkOuterVec* other);

struct UnkEntry_l6fb648;
using UnkEntryPairArray_l6fb648 = base::global::CRntSmallDictionary<u32, UnkEntry_l6fb648>;
void fn_71006fb648(UnkEntryPairArray_l6fb648* self, u32 capacity);

struct UnkList_l6fa570 {
    CRntVector<u32> items;

    ~UnkList_l6fa570() { items.Free(); }
};
static_assert(sizeof(UnkList_l6fa570) == 0x28, "");

struct UnkRecord_l6fa570 {
    CRntVector<UnkList_l6fa570> lists;  // 0x0
    u32 value;                          // 0x28

    UnkRecord_l6fa570() : lists(0xf), value(1) {}
    ~UnkRecord_l6fa570() { lists.Free(); }
};
static_assert(sizeof(UnkRecord_l6fa570) == 0x30, "");

struct UnkRegistry_l6fa570 {
    void* vtable;  // 0x0
    u8 pad_0x8[0x10];
    CRntSmallDictionary<u32, UnkRecord_l6fa570> records;  // 0x18
    u8 pad_0x40[0x58];
    CRntVector<u32> keys;  // 0x98
};
static_assert(__builtin_offsetof(UnkRegistry_l6fa570, keys) == 0x98, "layout");

void fn_71006fa570(UnkRegistry_l6fa570* self, u32 key, u32 value) {
    if (g_unk_7101a6b7f0 == key)
        return;
    auto& records = self->records;
    if (records.Find(key) == records.End()) {
        UnkRecord_l6fa570 record;
        if (records.count == records.capacity)
            fn_71006fb648(reinterpret_cast<UnkEntryPairArray_l6fb648*>(&records), records.step + records.count);
        records.keys[records.count] = key;
        UnkRecord_l6fa570* slot = &records.values[records.count];
        CopyConstructNestedRntVector(reinterpret_cast<UnkOuterVec*>(&slot->lists),
                                     reinterpret_cast<const UnkOuterVec*>(&record.lists));
        slot->value = record.value;
        ++records.count;
        self->keys.PushBack(key);
    }
    records.Find(key)->value = value;
}
