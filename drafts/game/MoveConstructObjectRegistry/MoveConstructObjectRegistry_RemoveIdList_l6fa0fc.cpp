// Unit 1115 (tools/tu_map.py): takes a list of object ids out of the record filed under a key. The objects of
// those ids lose the key, and the key is dropped once its record has no lists left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU1115.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

// One list of ids in a record.
struct UnkIdList_l6fa0fc {
    CRntVector<u32> ids;

    UnkIdList_l6fa0fc(UnkIdList_l6fa0fc&& other) : ids(static_cast<CRntVector<u32>&&>(other.ids)) {}
    ~UnkIdList_l6fa0fc() { ids.Free(); }
    bool Equals(const CRntVector<u32>& other) const {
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
    bool HasList(const CRntVector<u32>& ids) const {
        for (u32 i = 0; i < lists.count; ++i) {
            if (lists.data[i].Equals(ids))
                return true;
        }
        return false;
    }
    // The index of the list equal to `ids`, or the number of lists.
    u64 IndexOf(const CRntVector<u32>& ids) const {
        u64 i = 0;
        for (; i != lists.count; ++i) {
            if (lists.data[i].Equals(ids))
                break;
        }
        return i;
    }
};
static_assert(sizeof(UnkRecord_l6fa0fc) == 0x30, "layout");

struct UnkObj_l6fa0fc {
    u8 pad_0x0[0xc];
    u32 field_0xc;  // the key the object is filed under
};

struct UnkRecords_l6fa0fc;
// Takes the record at `record` out of the dictionary.
UnkRecord_l6fa0fc* fn_71006fb820(UnkRecords_l6fa0fc* self, UnkRecord_l6fa0fc* record);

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
        u64 i = IndexOfKey_l6fa0fc(*this, key);
        if (i == count)
            return;
        fn_71006fb820(this, &values[i]);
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

void fn_71006fa0fc(UnkRegistry_l6fa0fc* self, u32 key, const CRntVector<u32>* ids) {
    if (key == g_unk_7101a6b7f0 || ids->count == 0)
        return;

    UnkRecords_l6fa0fc& records = self->records;
    if (!records.Contains(key))
        return;

    if (records[key].HasList(*ids)) {
        UnkRecord_l6fa0fc& record = records[key];
        CRntVector<UnkIdList_l6fa0fc>& lists = record.lists;
        if (lists.count != 0) {
            u64 found = record.IndexOf(*ids);
            if (found != lists.count) {
                u32 index = found;
                if (index < lists.count) {
                    lists.data[index].~UnkIdList_l6fa0fc();
                    for (u32 i = index; i < lists.count - 1; ++i) {
                        new (&lists.data[i]) UnkIdList_l6fa0fc(static_cast<UnkIdList_l6fa0fc&&>(lists.data[i + 1]));
                        lists.data[i + 1].~UnkIdList_l6fa0fc();
                    }
                    lists.count = lists.count - 1;
                }
            }
        }
        for (u32 id : *ids) {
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
