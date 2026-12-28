// Unit 1176 (near CCentralUnitComponent): once the component is not in state 3, finds the navigation mesh
// groups named by its two handles (+0x578 and each 0x40-byte element of the list at +0x5e8) and re-applies
// the entries the mesh keeps for them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkParallelFind.h"
#include "base/global/CStrId.h"
#include "game/UnkArray_0x4.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkGenerator_7100288950;
struct UnkArray_0x4_7100288950;
void* fn_7100ec1278(UnkNavMeshManager* self, const base::global::CStrId* name);
void fn_7100288950(UnkGenerator_7100288950* self, const UnkArray_0x4_7100288950* entries);
void fn_7100288904(void* self, const UnkArray_0x4* entries);

struct UnkNamedObj_l771064 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkNamedHandle_l771064 : base::RefCounted {
    UnkNamedObj_l771064* object;  // 0x10
};

struct UnkMeshEntry_l771064 {
    u8 pad_0x0[0x28];
};

struct UnkMeshGroups_l771064 {
    u8 pad_0x0[0x310];
    UnkMeshEntry_l771064* values;  // 0x310
    CStrId* keys;
    u32 count;
};

// A handle to an object with a string id, taken from its source on first use (state 1 to 2).
struct UnkSourceA_l771064 {
    u8 source[0x28];
    s32 state;  // 0x28
    base::CountedRef ref;  // 0x30

    UnkNamedObj_l771064* Get() {
        if (state == 1) {
            {
                base::UnkRefPtrMember taken = fn_7100353be8(source);
                fn_710031d208(&ref, reinterpret_cast<base::CountedRef*>(&taken));
            }
            state = 2;
        }
        auto* handle = static_cast<UnkNamedHandle_l771064*>(ref.ptr);
        return handle ? handle->object : nullptr;
    }
};

struct UnkSourceB_l771064 {
    u8 source[0x28];
    s32 state;  // 0x28
    base::CountedRef ref;  // 0x30

    UnkNamedObj_l771064* Get() {
        if (state == 1) {
            {
                UnkRefPtr taken = fn_710023b580(source);
                fn_7100234f78(&ref, reinterpret_cast<const base::CountedRef*>(&taken));
            }
            state = 2;
        }
        auto* handle = static_cast<UnkNamedHandle_l771064*>(ref.ptr);
        return handle ? handle->object : nullptr;
    }
};

struct UnkListItem_l771064 {
    u8 pad_0x0[8];
    UnkSourceB_l771064 sink;  // 0x8
};
static_assert(sizeof(UnkListItem_l771064) == 0x40, "layout");

struct UnkComponent_l771064 {
    u8 pad_0x0[0x3f0];
    s32 mode;
    u8 pad_0x3f4[0x548 - 0x3f4];
    UnkSourceA_l771064 target;  // 0x548
    u8 pad_0x580[0x5b0 - 0x580];
    UnkSourceB_l771064 sink;  // 0x5b0
    UnkListItem_l771064* items;  // 0x5e8
    u32 item_count;
};
static_assert(__builtin_offsetof(UnkComponent_l771064, target) == 0x548, "layout");
static_assert(__builtin_offsetof(UnkComponent_l771064, sink) == 0x5b0, "layout");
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

// The mesh's entry named `name`, or null.
static inline UnkMeshEntry_l771064* FindEntry(UnkMeshGroups_l771064* mesh, const CStrId& name) {
    UnkMeshEntry_l771064* slot = UnkParallelFindSlot(mesh, name);
    return slot != &mesh->values[mesh->count] ? slot : nullptr;
}

void fn_7100771064(UnkComponent_l771064* self) {
    if (self->mode == 3)
        return;
    UnkNamedObj_l771064* target = self->target.Get();
    if (!target)
        return;
    void* group = fn_7100ec1278(NavMeshManager(), &target->name);
    auto* mesh = reinterpret_cast<UnkMeshGroups_l771064*>(NavMeshManager()->navmesh);
    if (!group || !mesh)
        return;
    if (self->sink.Get()) {
        if (UnkMeshEntry_l771064* entry = FindEntry(mesh, self->sink.Get()->name))
            fn_7100288950(static_cast<UnkGenerator_7100288950*>(group),
                          reinterpret_cast<const UnkArray_0x4_7100288950*>(entry));
    }
    for (UnkListItem_l771064 *item = self->items, *end = item + self->item_count; item != end; ++item) {
        if (UnkNamedObj_l771064* object = item->sink.Get()) {
            if (UnkMeshEntry_l771064* entry = FindEntry(mesh, object->name))
                fn_7100288904(group, reinterpret_cast<const UnkArray_0x4*>(entry));
        }
    }
}
