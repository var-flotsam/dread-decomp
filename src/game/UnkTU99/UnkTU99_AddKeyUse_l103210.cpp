// Unit 99 (base::snd::CSoundSystemATK): counts one more use of an entry whose key has a record in the
// system's map; the entry's id is listed, and the record's use counted, the first time only.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

// The record a key maps to: how many ids use it, at +0x14.
struct UnkKeyRecord_l103210 {
    u8 pad_0x0[0x14];
    u32 users;
};

using UnkKeyMap_l103210 = base::global::CRntDictionary<u64, UnkKeyRecord_l103210*>;

struct UnkKeyUseSystem_l103210 {
    u8 pad_0x0[0x400818];
    base::global::CRntVector<u64> ids;  // 0x400818
    u8 pad_0x400840[0x28];
    UnkKeyMap_l103210* records;  // 0x400868
};
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, ids) == 0x400818, "layout");
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, records) == 0x400868, "layout");

struct UnkKeyUser_l103210 {
    u64 id;
    u8 pad_0x8[0xc];
    u32 uses;  // 0x14
    u64 key;   // 0x18
};

// Whether the map holds `key` (its bucket is the key's low 32 bits modulo the bucket count).
static inline bool HasKey(const UnkKeyMap_l103210& map, u64 key) {
    if (!map.buckets.count)
        return false;
    UnkKeyMap_l103210::TNode** bucket = static_cast<u32>(key) % map.buckets.capacity + map.buckets.data;
    if (!bucket)
        return false;
    for (UnkKeyMap_l103210::TNode* node = *bucket; node; node = node->bucket_next) {
        if (node->key == key)
            return true;
    }
    return false;
}

// The record of a key that is in the map.
static inline UnkKeyRecord_l103210* RecordOf(const UnkKeyMap_l103210& map, u64 key) {
    UnkKeyMap_l103210::TNode* node = map.buckets.data[static_cast<u32>(key) % map.buckets.capacity];
    while (node->key != key)
        node = node->bucket_next;
    return node->value;
}

// Where `id` is in the list, or the end.
static inline u64* FindId(base::global::CRntVector<u64>& ids, const u64& id) {
    for (u32 i = 0; i < ids.count; ++i) {
        if (ids.data[i] == id)
            return &ids.data[i];
    }
    return ids.end();
}

void fn_7100103210(UnkKeyUseSystem_l103210* self, UnkKeyUser_l103210* user) {
    nn::os::GetCurrentThread();
    if (!user)
        return;
    if (!HasKey(*self->records, user->key))
        return;
    if (FindId(self->ids, user->id) == self->ids.end()) {
        ++RecordOf(*self->records, user->key)->users;
        self->ids.PushBack(user->id);
    }
    ++user->uses;
}
