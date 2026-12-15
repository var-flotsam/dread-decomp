// UnkTU365 (navmesh::CNavMeshGenerator): for a tracked item with a name that the generator has no key list for
// yet, makes an empty list under that name and fills it with the (cell, side) pairs whose side segment touches
// one of the item's entries. Names and layouts are placeholders.
#include <new>

#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU108.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

template <class V>
struct UnkIdMap;

void fn_710027efe8(UnkIdMap<UnkOwnedList>* self, u32 capacity);

struct UnkEntry {
    u8 pad_0x0[0x48];
};

struct UnkShape_l2a1bbc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkEntry* entries;  // 0xa8
    u32 entry_count;    // 0xb0
};
static_assert(__builtin_offsetof(UnkShape_l2a1bbc, entries) == 0xa8, "UnkShape_l2a1bbc layout");

struct UnkNamed_l2a1bbc {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkItem_l2a1bbc {
    u8 pad_0x0[0x18];
    UnkNamed_l2a1bbc* named;  // 0x18
    u8 pad_0x20[0x10];
    UnkShape_l2a1bbc* shape;  // 0x30
};
static_assert(__builtin_offsetof(UnkItem_l2a1bbc, shape) == 0x30, "UnkItem_l2a1bbc layout");

struct UnkKeyMap_l2a1bbc {
    CRntVector<UnkIdKindKey>* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    u32 IndexOf(const CStrId& key) const {
        u32 i = 0;
        for (; i < count; ++i)
            if (keys[i].data == key.data)
                break;
        return i;
    }
    CRntVector<UnkIdKindKey>* Find(const CStrId& key) const {
        const CStrId* k = keys;
        CRntVector<UnkIdKindKey>* v = values;
        CRntVector<UnkIdKindKey>* end = values + count;
        for (; v != end; ++v, ++k)
            if (k->data == key.data)
                break;
        return v;
    }
    CRntVector<UnkIdKindKey>* AppendKey(const CStrId& key) {
        new (&keys[count]) CStrId(key);
        return &values[count];
    }
};
static_assert(sizeof(UnkKeyMap_l2a1bbc) == 0x28, "UnkKeyMap_l2a1bbc layout");

struct UnkGenerator_l2a1bbc {
    u8 pad_0x0[0x310];
    UnkKeyMap_l2a1bbc key_lists;  // 0x310
};
static_assert(__builtin_offsetof(UnkGenerator_l2a1bbc, key_lists) == 0x310, "UnkGenerator_l2a1bbc layout");

struct UnkCollector_l2a1bbc {
    UnkGenerator_l2a1bbc* generator;
};

static inline UnkNavMesh* AsMesh(UnkGenerator_l2a1bbc* g) { return reinterpret_cast<UnkNavMesh*>(g); }

void fn_71002a1bbc(UnkCollector_l2a1bbc* self, UnkItem_l2a1bbc* item) {
    CStrId* id = item->named ? &item->named->name : &g_empty_str_id;
    if (id->data == &g_string_pool->empty)
        return;

    UnkKeyMap_l2a1bbc& map = self->generator->key_lists;
    if (map.Find(*id) != &map.values[map.count])
        return;

    base::IAllocator* allocator = GetDefaultAllocator();
    if (map.count == map.capacity)
        fn_710027efe8(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&map), map.step + map.count);
    CRntVector<UnkIdKindKey>* slot = map.AppendKey(*id);
    slot->data = nullptr;
    slot->count = 0;
    slot->capacity = 0;
    slot->step = 10;
    slot->grow_on_access = true;
    slot->flags = 0xf;
    slot->allocator = allocator;
    ++map.count;

    UnkGenerator_l2a1bbc* generator = self->generator;
    CRntVector<UnkIdKindKey>* keys = &generator->key_lists.values[generator->key_lists.IndexOf(*id)];

    for (u16 cell_index = 0; cell_index < fn_710027a320(AsMesh(self->generator)); ++cell_index) {
        UnkNavMeshCell* cell = fn_710027a33c(AsMesh(self->generator), cell_index);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            UnkNavMeshSideSegment segment = {};
            segment.field_0x10 = -1.0f;
            fn_71002afea8(cell, &side, &segment);

            UnkShape_l2a1bbc* shape = item->shape;
            u32 kind = shape->GetKind();
            if (!shape || kind != 16)
                continue;
            for (UnkEntry* entry = shape->entries; entry != shape->entries + shape->entry_count; ++entry) {
                if (fn_7100116de0(entry, &segment.start, 1, 1, 1.0f) || fn_7100116de0(entry, &segment.end, 1, 1, 1.0f)) {
                    UnkIdKindKey key(cell_index, side);
                    keys->PushBack(key);
                    break;
                }
            }
        }
    }
}
