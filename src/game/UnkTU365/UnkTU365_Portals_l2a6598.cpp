// Unit 365 (navmesh::CNavMeshGenerator): for each side of a cell that is not blocked and whose two vertices
// are allowed, asks every portal source for the portals across it and records each one under the cell it
// leads to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActionSet.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU365.h"
#include "reflected/CCharClass.h"
#include "UnkClone.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);
void fn_71002a6ab8(UnkCountedRefArrays_l2a6d38* self, const UnkCountedRefArrays_l2a6d38* other);

__attribute__((visibility("hidden"))) extern const u64 g_unk_7101648ce0;

struct UnkWordObject {
    u32 field_0x0;
    UnkObject_0x100 object;
};

struct UnkClone_fn_7100279a5c;
using UnkPortalSlot_l2a6598 = UnkCloneElem<UnkClone_fn_7100279a5c, 8>;
extern template UnkPortalSlot_l2a6598& base::global::CRntVector<UnkPortalSlot_l2a6598>::GrowAt(u32);

// A list of vertex ids.
struct UnkVertexIds_l2a6598 {
    u16* ids;
    u32 count;
};

// A portal a source reports: a 0x100-byte record whose word at +2 is the cell it leads to.
struct UnkPortal_l2a6598 {
    u16 field_0x0;
    u16 cell;
    u8 pad_0x4[0xfc];
};

struct UnkKeyInfo_l2a6598 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkKeyHolder_l2a6598 {
    UnkKeyInfo_l2a6598* info;
};

struct UnkGenParams_l2a6598 {
    u8 pad_0x0[0x218];
    u32 neighbour_flags;  // 0x218
    u8 pad_0x21c[0xc];
    u32 cell_flags;  // 0x228
};

// Up to ten portals, destroyed with the list.
struct UnkPortalList_l2a6598 {
    u32 count;
    u8 storage[10 * sizeof(UnkPortal_l2a6598)];

    UnkPortalList_l2a6598() : count(0) {}
    ~UnkPortalList_l2a6598() {
        for (u64 i = 0; i < count; ++i)
            fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(begin() + i));
    }
    UnkPortal_l2a6598* begin() { return reinterpret_cast<UnkPortal_l2a6598*>(storage); }
    UnkPortal_l2a6598* end() { return begin() + count; }
};

// A source of portals.
struct UnkPortalSource_l2a6598 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void FindPortals(void* action, UnkNavMesh* mesh, u32 flags, u16 cell, u8 side, void* blocked,
                             UnkPortalList_l2a6598* out, u32 cell_flags, u32 neighbour_flags);
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual UnkKeyHolder_l2a6598* KeyHolder();
};

struct UnkPortalSources_l2a6598 {
    u8 pad_0x0[0x68];
    UnkPortalSource_l2a6598** entries;  // 0x68
    u32 count;                          // 0x70
};

// The character class's action sets, at +0xd0.
struct UnkCharClassView_l2a6598 {
    u8 pad_0x0[0xd0];
    UnkCountedRefArrays_l2a6d38 action_sets;
};

namespace {

// A copy of a table of action sets, freed when it goes out of scope.
struct UnkActionSetCopy_l2a6598 {
    UnkCountedRef_l2a6d38* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkActionSetCopy_l2a6598(const UnkCountedRefArrays_l2a6d38* other) {
        fn_71002a6ab8(reinterpret_cast<UnkCountedRefArrays_l2a6d38*>(this), other);
    }
    ~UnkActionSetCopy_l2a6598() {
        if (keys) {
            for (u64 i = 0; i < count; ++i)
                keys[i].~CStrId();
        }
        if (values) {
            for (u64 i = 0; i < count; ++i)
                values[i].~UnkCountedRef_l2a6d38();
        }
        count = 0;
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

}  // namespace

struct UnkPortalContext_l2a6598 {
    UnkNavMesh* mesh;
    void** blocked;
    UnkVertexIds_l2a6598** allowed;
    UnkPortalSources_l2a6598* sources;
    CRntVector<UnkPortalSlot_l2a6598>* records;
    u32* record_count;
    base::reflection::ReflectedObject** char_class;
    UnkGenParams_l2a6598** params;
};

// The place of a vertex id in the list; the list's end when it is not there.
inline const u16* FindId_l2a6598(const UnkVertexIds_l2a6598* list, const u16& id) {
    u64 i = 0;
    for (; i < list->count; ++i) {
        if (list->ids[i] == id)
            break;
    }
    return list->ids + i;
}

struct UnkNavLinkBuilder_l2a0d14;  // The caller's name for the context.

void fn_71002a6598(UnkNavLinkBuilder_l2a0d14* builder, u16 cell_id) {
    auto* self = reinterpret_cast<UnkPortalContext_l2a6598*>(builder);
    UnkNavMeshCell* cell = fn_710027a33c(self->mesh, cell_id);
    if (!cell->flag)
        return;
    for (u8 side = 0; side < cell->field_0x10; ++side) {
        void* blocked = *self->blocked;
        if (blocked && fn_71002882d0(blocked, cell_id, side))
            continue;

        UnkNavMeshSidePair pair = fn_71002afe60(fn_710027a33c(self->mesh, cell_id), &side);
        const UnkVertexIds_l2a6598* allowed = *self->allowed;
        bool has_a = !allowed || FindId_l2a6598(allowed, pair.a) != allowed->ids + allowed->count;
        bool has_b = !allowed || FindId_l2a6598(allowed, pair.b) != allowed->ids + allowed->count;
        if (!has_a || !has_b)
            continue;

        u32 reason = 0;
        UnkGenParams_l2a6598* params = *self->params;
        if (!fn_71002b106c(self->mesh, cell_id, side, params->cell_flags, params->neighbour_flags, &reason))
            continue;

        UnkPortalSources_l2a6598* sources = self->sources;
        if (sources->count == 0)
            continue;
        u32 index = 0;
        for (UnkPortalSource_l2a6598** it = sources->entries; it != &self->sources->entries[self->sources->count];
             ++it, ++index) {
            UnkPortalSource_l2a6598* source = *it;
            if (!source)
                continue;

            base::reflection::ReflectedObject* obj = *self->char_class;
            UnkCharClassView_l2a6598* char_class =
                obj && fn_710009d50c(obj->refl_GetDynamicClass(), CCharClass::refl_GetClass())
                    ? reinterpret_cast<UnkCharClassView_l2a6598*>(obj)
                    : nullptr;
            UnkActionSetCopy_l2a6598 sets(&char_class->action_sets);

            void* action = nullptr;
            for (UnkCountedRef_l2a6d38 *set = sets.values, *end = set + sets.count; set != end; ++set) {
                base::core::CAsset* res = set->ptr;
                if (res)
                    ++res->ref_count;
                u64 key = source->KeyHolder()->info->key;
                action = fn_7100b8c61c(reinterpret_cast<UnkActionSetMap*>(res), &key, &g_unk_7101648ce0);
                if (!action) {
                    for (u32 i = 0; i < 20; ++i) {
                        key = source->KeyHolder()->info->key;
                        u64 variant = fn_71002a6bdc(i);
                        action = fn_7100b8c61c(reinterpret_cast<UnkActionSetMap*>(res), &key, &variant);
                        if (action)
                            break;
                    }
                }
                if (res && --res->ref_count == 0)
                    fn_710001737c(res);
                if (action)
                    break;
            }

            UnkPortalList_l2a6598 portals;
            source->FindPortals(action, self->mesh, 0, cell_id, side, *self->blocked, &portals, (*self->params)->cell_flags,
                                (*self->params)->neighbour_flags);
            for (UnkPortal_l2a6598* portal = portals.begin(); portal != portals.end(); ++portal) {
                CRntVector<UnkWordObject>* records =
                    *reinterpret_cast<CRntVector<UnkWordObject>**>(self->records->GrowAt(portal->cell).data);
                {
                    UnkWordObject record = {index, *reinterpret_cast<UnkObject_0x100*>(portal)};
                    fn_71002a1778(records, &record);
                }
                ++*self->record_count;
            }
        }
    }
}
