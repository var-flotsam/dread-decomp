// UnkTU365 (navmesh::CNavMeshGenerator): for a named item the mesh has no key list for yet, adds one
// and fills it with the (cell, side) pairs whose side touches one of the item's entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkIdKindKey.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU108.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CStrId;

using UnkKeyList_l2a1bbc = base::global::CRntVector<UnkIdKindKey>;
using UnkKeyLists_l2a1bbc = base::global::CRntSmallDictionary<CStrId, UnkKeyList_l2a1bbc>;

struct UnkOwnedList;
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

struct UnkGenerator_l2a1bbc {
    u8 pad_0x0[0x310];
    UnkKeyLists_l2a1bbc key_lists;  // 0x310
};
static_assert(__builtin_offsetof(UnkGenerator_l2a1bbc, key_lists) == 0x310, "UnkGenerator_l2a1bbc layout");

struct UnkGenerator_l2a18ac;

// What the trackers are handed to: the generator.
struct UnkCollector_l2a18ac {
    UnkGenerator_l2a18ac* generator;
};

inline UnkKeyLists_l2a1bbc& KeyLists_l2a1bbc(UnkGenerator_l2a18ac* g) {
    return reinterpret_cast<UnkGenerator_l2a1bbc*>(g)->key_lists;
}

inline UnkNavMesh* AsMesh_l2a1bbc(UnkGenerator_l2a18ac* g) {
    return reinterpret_cast<UnkNavMesh*>(g);
}

// Adds `list` under `id` at the end.
inline void AddList_l2a1bbc(UnkKeyLists_l2a1bbc& lists, const CStrId& id, UnkKeyList_l2a1bbc&& list) {
    if (lists.count == lists.capacity)
        fn_710027efe8(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&lists), lists.step + lists.count);
    new (&lists.keys[lists.count]) CStrId(id);
    new (&lists.values[lists.count]) UnkKeyList_l2a1bbc(static_cast<UnkKeyList_l2a1bbc&&>(list));
    ++lists.count;
}

void fn_71002a1bbc(UnkCollector_l2a18ac* self, void* item_) {
    UnkItem_l2a1bbc* item = static_cast<UnkItem_l2a1bbc*>(item_);
    const CStrId& id = item->named ? item->named->name : g_empty_str_id;
    if (id.data == &g_string_pool->empty)
        return;

    UnkKeyLists_l2a1bbc& lists = KeyLists_l2a1bbc(self->generator);
    if (lists.Find(id) != lists.End())
        return;
    AddList_l2a1bbc(lists, id, UnkKeyList_l2a1bbc(0xf));

    UnkKeyList_l2a1bbc* keys = KeyLists_l2a1bbc(self->generator).Find(id);
    for (u16 i = 0; i < fn_710027a320(AsMesh_l2a1bbc(self->generator)); ++i) {
        UnkNavMeshCell* cell = fn_710027a33c(AsMesh_l2a1bbc(self->generator), i);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            UnkNavMeshSideSegment segment;
            segment.start = {0.0f, 0.0f};
            segment.end = {0.0f, 0.0f};
            segment.field_0x10 = -1.0f;
            fn_71002afea8(cell, &side, &segment);

            UnkShape_l2a1bbc* shape = item->shape;
            u32 kind = shape->GetKind();
            if (shape && kind == 16) {
                for (UnkEntry* entry = shape->entries; entry != shape->entries + shape->entry_count; ++entry) {
                    if (fn_7100116de0(entry, &segment.start, 1, 1, 1.0f) ||
                        fn_7100116de0(entry, &segment.end, 1, 1, 1.0f)) {
                        keys->PushBackCopy(UnkIdKindKey(i, side));
                        break;
                    }
                }
            }
        }
    }
}
