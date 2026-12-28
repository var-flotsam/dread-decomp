// Unit 271 of tools/tu_map.py (base::reflection names): adds an object to the registry's dictionaries keyed
// by the CRC-64 of its name, unless already there: to the one of all objects, then by its kind to the one of
// kind 2 or kind 0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CName.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkRegMap_l1ee994 = base::global::CRntDictionary<base::global::CName, const void*>;

struct UnkRegistry_l1ee994 {
    u8 pad_0x0[0x30];
    UnkRegMap_l1ee994 all;     // 0x30
    UnkRegMap_l1ee994 kind2;   // 0x78
    UnkRegMap_l1ee994 kind16;  // 0xc0
};

struct UnkRegKind_l1ee994 {
    s32 kind;
    u8 pad_0x4[0xc];
    const void* entry;  // 0x10: what the kind's dictionary holds
};

struct UnkRegObject_l1ee994 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::global::CStrId name;  // 0x10

    const UnkRegKind_l1ee994* vf_0x88() {
        return reinterpret_cast<const UnkRegKind_l1ee994* (*)(UnkRegObject_l1ee994*)>(vtable[0x88 / 8])(this);
    }
};

// The bucket vector's operator[], with its bounds check.
static inline UnkRegMap_l1ee994::TNode* const* ElementAt(const base::global::CRntVector<UnkRegMap_l1ee994::TNode*>& vector,
                                                         u32 index) {
    if (vector.count <= index)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    return vector.data + index;
}

// The key's bucket, with the bucket vector's bounds check, or null while there are no buckets.
static inline UnkRegMap_l1ee994::TNode* const* BucketOf(const UnkRegMap_l1ee994& map,
                                                        const base::global::CName& key) {
    if (map.buckets.count == 0)
        return nullptr;
    u32 index = base::global::CRntDictionaryHash<base::global::CName>::Of(key) % map.buckets.capacity;
    return ElementAt(map.buckets, index);
}

static inline bool Contains(const UnkRegMap_l1ee994& map, const base::global::CName& key) {
    UnkRegMap_l1ee994::TNode* const* bucket = BucketOf(map, key);
    if (!bucket)
        return false;
    for (UnkRegMap_l1ee994::TNode* node = *bucket; node; node = node->bucket_next)
        if (node->key.hash == key.hash)
            return true;
    return false;
}

void fn_71001ee994(UnkRegistry_l1ee994* self, UnkRegObject_l1ee994* obj) {
    const base::global::CName key(obj->name.Text());
    if (!Contains(self->all, key))
        self->all.InsertChecked(key, obj);
    switch (obj->vf_0x88()->kind) {
    case 2:
        if (!Contains(self->kind2, key))
            self->kind2.InsertChecked(key, obj->vf_0x88()->entry);
        break;
    case 0x10:
        if (!Contains(self->kind16, key))
            self->kind16.InsertChecked(key, obj->vf_0x88()->entry);
        break;
    }
}
