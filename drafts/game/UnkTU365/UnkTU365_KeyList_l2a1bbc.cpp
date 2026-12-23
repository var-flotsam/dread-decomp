// UnkTU365 (navmesh::CNavMeshGenerator): for a named item the mesh has no key list for yet, adds one
// and fills it with the (cell, side) pairs whose side touches one of the item's entries. Names and layouts are placeholders.
#include <new>

#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU108.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CStrId;

struct UnkOwnedList;

template <class V>
struct UnkIdMap;
void fn_710027efe8(UnkIdMap<UnkOwnedList>* self, u32 capacity);

struct UnkEntry {
    u8 pad_0x0[0x48];
};

// A map from string ids to values: two arrays of `capacity` entries, grown together by an
// out-of-line reserve per value type (src/base/tunable/CTunable/fn_71001358e0.cpp's UnkIdMap).
template <class V>
struct UnkNavLoadMap {
    V* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    // The index of `key`, or the count when it is not there.
    u32 IndexOf(const CStrId& key) const {
        u32 i = 0;
        for (; i < count; ++i)
            if (keys[i].data == key.data)
                break;
        return i;
    }
    V* Find(const CStrId& key) const {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return &values[count];
    }
    // Copies the key in after the last one and returns the value slot beside it (the caller fills
    // it and counts it).
    V* AppendKey(const CStrId& key) {
        new (&keys[count]) CStrId(key);
        return &values[count];
    }
};
static_assert(sizeof(UnkNavLoadMap<u32>) == 0x28, "UnkNavLoadMap layout");

template <class T>
static inline void InitVector(base::global::CRntVector<T>* v, T* data, u32 capacity, base::IAllocator* allocator) {
    v->data = data;
    v->count = 0;
    v->capacity = capacity;
    v->step = 10;
    v->grow_on_access = true;
    v->flags = 0xf;
    v->allocator = allocator;
}

// CRntVector's EmplaceBack with its growth, as a helper of this file.
static inline void AppendKeyPair(base::global::CRntVector<UnkIdKindKey>* list, UnkIdKindKey&& key) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = (n / list->step + 1) * list->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    if (old_capacity < new_capacity) {
        UnkIdKindKey* p = static_cast<UnkIdKindKey*>(
            list->allocator->Allocate((u64)new_capacity * sizeof(UnkIdKindKey), 8, list->flags));
        if (list->data) {
            UnkIdKindKey* src = list->data;
            UnkIdKindKey* dst = p;
            for (u32 i = 0; i < list->count; ++i, ++dst, ++src) {
                new (dst) UnkIdKindKey(static_cast<UnkIdKindKey&&>(*src));
                src->~UnkIdKindKey();
            }
            list->allocator->Free(list->data);
        }
        list->data = p;
        list->capacity = new_capacity;
        n = list->count;
    }
    new (&list->data[n]) UnkIdKindKey(static_cast<UnkIdKindKey&&>(key));
    ++list->count;
}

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

struct UnkGenerator_l2a1bbc {
    u8 pad_0x0[0x310];
    UnkNavLoadMap<base::global::CRntVector<UnkIdKindKey>> key_lists;  // 0x310
};
static_assert(__builtin_offsetof(UnkGenerator_l2a1bbc, key_lists) == 0x310, "UnkGenerator_l2a1bbc layout");

struct UnkCollector_l2a1bbc {
    UnkGenerator_l2a1bbc* generator;
};

static inline UnkNavMesh* AsMesh(UnkGenerator_l2a1bbc* g) { return reinterpret_cast<UnkNavMesh*>(g); }

void fn_71002a1bbc(UnkCollector_l2a1bbc* self, UnkItem_l2a1bbc* item) {
    const CStrId& id = item->named ? item->named->name : g_empty_str_id;
    if (id.data == &g_string_pool->empty)
        return;

    auto& map = self->generator->key_lists;
    if (map.Find(id) != &map.values[map.count])
        return;

    base::IAllocator* allocator = GetDefaultAllocator();
    if (map.count == map.capacity)
        fn_710027efe8(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&map), map.step + map.count);
    InitVector(map.AppendKey(id), static_cast<UnkIdKindKey*>(nullptr), 0, allocator);
    ++map.count;

    const u32 index = self->generator->key_lists.IndexOf(id);
    base::global::CRntVector<UnkIdKindKey>* keys = &self->generator->key_lists.values[index];

    for (u16 i = 0; i < fn_710027a320(AsMesh(self->generator)); ++i) {
        UnkNavMeshCell* cell = fn_710027a33c(AsMesh(self->generator), i);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            UnkNavMeshSideSegment segment = {{}, {}, -1.0f};
            fn_71002afea8(cell, &side, &segment);

            UnkShape_l2a1bbc* shape = item->shape;
            u32 kind = shape->GetKind();
            if (shape && kind == 16) {
                for (UnkEntry* entry = shape->entries; entry != shape->entries + shape->entry_count; ++entry) {
                    if (fn_7100116de0(entry, &segment.start, 1, 1, 1.0f) ||
                        fn_7100116de0(entry, &segment.end, 1, 1, 1.0f)) {
                        UnkIdKindKey key(i, side);
                        AppendKeyPair(keys, static_cast<UnkIdKindKey&&>(key));
                        break;
                    }
                }
            }
        }
    }
}
