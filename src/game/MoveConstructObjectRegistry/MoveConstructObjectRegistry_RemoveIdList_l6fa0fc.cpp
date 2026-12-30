// Unit 1115 (tools/tu_map.py): takes a list of object ids out of the record filed under a key. The objects of
// those ids lose the key, and the key is dropped once its record has no lists left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkLuaDoorTarget.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

// One list of ids in a record.
struct UnkIdList_l6fa0fc {
    CRntVector<s32> ids;

    UnkIdList_l6fa0fc(UnkIdList_l6fa0fc&& other) : ids(static_cast<CRntVector<s32>&&>(other.ids)) {}
    ~UnkIdList_l6fa0fc() { ids.Free(); }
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
static_assert(sizeof(UnkIdList_l6fa0fc) == 0x28, "layout");

// A record: the id lists filed under one key.
struct UnkRecord_l6fa0fc {
    CRntVector<UnkIdList_l6fa0fc> lists;
    u32 field_0x28;

    // Whether the record holds a list equal to `ids`.
    bool HasList(const CRntVector<s32>& ids) const {
        for (u32 i = 0; i < lists.count; ++i) {
            if (lists.data[i].Equals(ids))
                return true;
        }
        return false;
    }
    // Takes the list at `index` out, moving the later ones down.
    inline void RemoveAt(u32 index) {
        if (index < lists.count) {
            lists.data[index].~UnkIdList_l6fa0fc();
            for (u32 i = index; i < lists.count - 1; ++i) {
                new (lists.data + i) UnkIdList_l6fa0fc(static_cast<UnkIdList_l6fa0fc&&>(*(lists.data + i + 1)));
                (lists.data + i + 1)->~UnkIdList_l6fa0fc();
            }
            lists.count = lists.count - 1;
        }
    }
};
static_assert(sizeof(UnkRecord_l6fa0fc) == 0x30, "layout");

struct UnkObj_l6fa0fc {
    u8 pad_0x0[0xc];
    u32 field_0xc;  // the key the object is filed under
};

// Takes the record at `it` out of the dictionary.
struct UnkRecordTable_l6fb820;
struct UnkRecord_l6fb820;
UnkRecord_l6fb820* fn_71006fb820(UnkRecordTable_l6fb820* self, UnkRecord_l6fb820* it);

// The place of `key` in the dictionary, or the count when it is not filed.
template <class V>
inline u64 IndexOfKey_l6fa0fc(const CRntSmallDictionary<u32, V>& dictionary, u32 key) {
    u64 i = 0;
    for (; i != dictionary.count; ++i) {
        if (dictionary.keys[i] == key)
            break;
    }
    return i;
}

// The records by key.
struct UnkRecords_l6fa0fc : CRntSmallDictionary<u32, UnkRecord_l6fa0fc> {
    bool Contains(u32 key) { return Find(key) != End(); }
    UnkRecord_l6fa0fc& operator[](u32 key) { return values[IndexOfKey_l6fa0fc(*this, key)]; }
    void Erase(u32 key) {
        if (count == 0)
            return;
        UnkRecord_l6fa0fc* it = Find(key);
        if (it == End())
            return;
        fn_71006fb820(reinterpret_cast<UnkRecordTable_l6fb820*>(this), reinterpret_cast<UnkRecord_l6fb820*>(it));
    }
};

// The objects by id.
struct UnkObjects_l6fa0fc : CRntSmallDictionary<u32, UnkObj_l6fa0fc*> {
    UnkObj_l6fa0fc*& operator[](u32 id) {
        u64 i = IndexOfKey_l6fa0fc(*this, id);
        return values[i];
    }
};

struct UnkRegistry_l6fa0fc {
    u8 pad_0x0[0x18];
    UnkRecords_l6fa0fc records;  // 0x18
    UnkObjects_l6fa0fc index;     // 0x40
    u8 pad_0x68[0x30];
    CRntVector<u32> keys;  // 0x98
};
static_assert(__builtin_offsetof(UnkRegistry_l6fa0fc, keys) == 0x98, "layout");

void fn_71006fa0fc(UnkLuaDoorObj* registry, s32 value, CRntVector<s32>* ids) {
    auto* self = reinterpret_cast<UnkRegistry_l6fa0fc*>(registry);
    const u32 key = value;
    if (key == g_unk_7101a6b7f0 || ids->count == 0)
        return;

    UnkRecords_l6fa0fc& records = self->records;
    if (!records.Contains(key))
        return;

    if (records[key].HasList(*ids)) {
        UnkRecord_l6fa0fc& record = records[key];
        for (u64 i = 0; i != record.lists.count; ++i) {
            if (record.lists.data[i].Equals(*ids)) {
                record.RemoveAt(i);
                break;
            }
        }
        for (s32 id : *ids) {
            UnkObj_l6fa0fc* obj = self->index[id];
            if (obj != nullptr)
                obj->field_0xc = g_unk_7101a6b7f0;
        }
    }

    if (records.Find(key)->lists.count == 0) {
        records.Erase(key);
        self->keys.Remove(key);
    }
}
