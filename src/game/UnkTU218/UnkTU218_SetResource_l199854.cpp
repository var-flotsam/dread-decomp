// Unit 218 of tools/tu_map.py: puts the decal resource loaded from a path into a slot, swapping it into the
// records that held the slot's old one, and keys the slot under the path's name in a dictionary.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU211.h"
#include "game/UnkTU228.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkIdMap_ovb0215;
struct UnkIdNode_ovb0215;
UnkIdNode_ovb0215* fn_7100199be0(UnkIdMap_ovb0215* self, const CStrId* key);

using UnkSlotByName_l199854 = base::global::CRntDictionary<CStrId, u32>;

// A record that refers to a resource (0x20 bytes).
struct UnkResourceUser_l199854 {
    u8 pad_0x0[0x8];
    UnkDecalResource* resource;  // 0x8
    u8 pad_0x10[0x10];
};

struct UnkResourceSlots_l199854 {
    u8 pad_0x0[0x2c];
    u32 slot_count;  // 0x2c
    u8 pad_0x30[0x4];
    u32 user_count;                  // 0x34
    UnkResourceUser_l199854* users;  // 0x38
    u8 pad_0x40[0x8];
    UnkDecalResource** slots;  // 0x48
    u8 pad_0x50[0x88];
    UnkSlotByName_l199854 slot_by_name;  // 0xd8
};
static_assert(__builtin_offsetof(UnkResourceSlots_l199854, slot_by_name) == 0xd8, "layout");

// The key's bucket, with the bucket vector's bounds check, or null while there are no buckets.
inline UnkSlotByName_l199854::TNode* const* BucketOf(const UnkSlotByName_l199854& map, const CStrId& key) {
    if (map.buckets.count == 0)
        return nullptr;
    u32 index = key.Hash() % map.buckets.capacity;
    if (map.buckets.count <= index)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    return map.buckets.data + index;
}

inline u32* FindSlot(const UnkSlotByName_l199854& map, const CStrId& key) {
    UnkSlotByName_l199854::TNode* const* bucket = BucketOf(map, key);
    if (!bucket)
        return nullptr;
    for (UnkSlotByName_l199854::TNode* node = *bucket; node; node = node->bucket_next)
        if (node->key == key)
            return &node->value;
    return nullptr;
}

inline UnkSlotByName_l199854::TNode* FindSlotNode(const UnkSlotByName_l199854& map, const CStrId& key) {
    UnkSlotByName_l199854::TNode* const* bucket = BucketOf(map, key);
    if (!bucket)
        return nullptr;
    for (UnkSlotByName_l199854::TNode* node = *bucket; node; node = node->bucket_next)
        if (node->key == key)
            return node;
    return nullptr;
}

inline const CFilePathStrId* AddressOf(const CFilePathStrId& id) {
    return &id;
}

bool fn_7100199854(UnkResourceSlots_l199854* self, const CFilePathStrId& path, u32 index) {
    if (index >= self->slot_count)
        return false;
    ++path.data->reads;
    CStrId name(path.data->string, true);
    if (FindSlot(self->slot_by_name, name) && FindSlotNode(self->slot_by_name, name)->value == index)
        return true;

    // The loader takes its own copy of the path, gone after the call.
    UnkDecalResource* resource = fn_710019ffe8(g_unk_716e352450, AddressOf(CFilePathStrId(path)), false);
    if (UnkDecalResource* old = self->slots[index]) {
        for (u64 i = 0; i < self->user_count; ++i)
            if (self->users[i].resource == old)
                self->users[i].resource = resource;
        fn_71001a080c(g_unk_716e352450, self->slots[index]);
    }
    self->slots[index] = resource;

    UnkSlotByName_l199854& map = self->slot_by_name;
    for (UnkSlotByName_l199854::TNode* node = map.first; node; node = node->next) {
        if (node->value == index) {
            fn_7100199be0(reinterpret_cast<UnkIdMap_ovb0215*>(&map), &node->key);
            break;
        }
    }
    if (FindSlot(map, name))
        FindSlotNode(map, name)->value = index;
    else
        map.Insert(name, index);
    return true;
}
