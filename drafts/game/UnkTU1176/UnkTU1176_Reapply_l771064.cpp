// Unit 1176 (near CCentralUnitComponent): once the component is not in state 3, finds the navigation mesh
// groups named by its two handles (+0x578 and each 0x40-byte element of the list at +0x5e8) and re-applies
// the entries the mesh keeps for them. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkParallelFind.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkArray_0x4.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

void* fn_7100ec1278(UnkNavMeshManager* self, const CStrId* name);
void fn_7100288950(void* self, const UnkArray_0x4* entries);
void fn_7100288904(void* self, const UnkArray_0x4* entries);

struct UnkHandleObj_l771064 : base::RefCounted {
    u64 field_0x10;
};

struct UnkNamedObj_l771064 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkHandleRef_l771064 : base::RefCounted {
    UnkNamedObj_l771064* field_0x10;
};

struct UnkMeshEntry_l771064 {
    u8 pad_0x0[0x28];
};

struct UnkMeshGroups_l771064 {
    u8 pad_0x0[0x310];
    UnkMeshEntry_l771064* values;
    CStrId* keys;
    u32 count;
};

struct UnkListItem_l771064 {
    u8 field_0x0[8];
    u8 field_0x8[0x28];
    s32 state;
    u8 pad_0x34[4];
    base::CountedRef ref;
};
static_assert(sizeof(UnkListItem_l771064) == 0x40, "layout");

struct UnkComponent_l771064 {
    u8 pad_0x0[0x3f0];
    s32 mode;
    u8 pad_0x3f4[0x548 - 0x3f4];
    u8 field_0x548[0x28];
    s32 state;
    u8 pad_0x574[4];
    base::CountedRef ref;
    u8 pad_0x580[0x5b0 - 0x580];
    u8 field_0x5b0[0x28];
    s32 sinkState;
    u8 pad_0x5dc[4];
    base::CountedRef sink;
    UnkListItem_l771064* items;
    u32 itemCount;
};
static_assert(__builtin_offsetof(UnkComponent_l771064, state) == 0x570, "layout");
static_assert(__builtin_offsetof(UnkComponent_l771064, ref) == 0x578, "layout");
static_assert(__builtin_offsetof(UnkComponent_l771064, sinkState) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkComponent_l771064, sink) == 0x5e0, "layout");
static_assert(__builtin_offsetof(UnkComponent_l771064, items) == 0x5e8, "layout");

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* m = g_unk_71726a4510;
    if (!m) {
        m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return m;
}

static inline void TakeRef_l771064(UnkComponent_l771064* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x548);
            fn_710031d208(&self->ref, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

static inline void TakeSink_l771064(UnkComponent_l771064* self) {
    if (self->sinkState == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->field_0x5b0);
            fn_7100234f78(&self->sink, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->sinkState = 2;
    }
}

static inline UnkMeshEntry_l771064* FindEntry_l771064(UnkMeshGroups_l771064* mesh, UnkNamedObj_l771064* named) {
    UnkMeshEntry_l771064* slot = UnkParallelFindSlot(mesh, named->name);
    return slot != &mesh->values[mesh->count] && slot ? slot : nullptr;
}

void fn_7100771064(UnkComponent_l771064* self) {
    if (self->mode == 3)
        return;
    TakeRef_l771064(self);
    auto* held = static_cast<UnkHandleRef_l771064*>(self->ref.ptr);
    if (!held)
        return;
    UnkNamedObj_l771064* named = held->field_0x10;
    if (!named)
        return;
    void* group = fn_7100ec1278(NavMeshManager(), &named->name);
    auto* mesh = reinterpret_cast<UnkMeshGroups_l771064*>(NavMeshManager()->navmesh);
    if (!group || !mesh)
        return;
    TakeSink_l771064(self);
    auto* sink = static_cast<UnkHandleObj_l771064*>(self->sink.ptr);
    if ((sink ? sink->field_0x10 : 0) != 0) {
        UnkMeshEntry_l771064* entry = FindEntry_l771064(mesh, reinterpret_cast<UnkNamedObj_l771064*>(sink->field_0x10));
        if (entry)
            fn_7100288950(group, reinterpret_cast<const UnkArray_0x4*>(entry));
    }
    UnkListItem_l771064* end = self->items + self->itemCount;
    for (UnkListItem_l771064* item = self->items; item != end; ++item) {
        if (item->state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(item->field_0x8);
                fn_7100234f78(&item->ref, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            item->state = 2;
        }
        auto* handle = static_cast<UnkHandleRef_l771064*>(item->ref.ptr);
        if (!handle || !handle->field_0x10)
            continue;
        UnkMeshEntry_l771064* entry = FindEntry_l771064(mesh, handle->field_0x10);
        if (entry)
            fn_7100288904(group, reinterpret_cast<const UnkArray_0x4*>(entry));
    }
}
