// Unit 1176 (near CCentralUnitComponent): sets the central unit up: gives each owned emitter its navigation
// mesh entries, tells the linked spawn point, listens to or poses the linked actor by the unit's mode, restores
// the saved state and, from state 5 on, leaves the actor switched off in its end pose.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkParallelFind.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CActorComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2704.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <atomic>

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkComponent_l771064;
struct UnkUnit_l771358;
struct UnkScaled370_b66a2;
struct UnkHashTable;
void fn_7100771358(UnkUnit_l771358* self);
void fn_71002b24d0(UnkScaled370_b66a2* self, f32 value);
void fn_71002b26fc(UnkHashTable* self, u16 id, u8 kind);

struct UnkNamedObj_l770624 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkNamedHandle_l770624 : base::RefCounted {
    UnkNamedObj_l770624* object;  // 0x10
};

struct UnkMeshKey_l770624 {
    u16 id;
    u8 kind;
    u8 pad_0x3;
};

struct UnkMeshEntry_l770624 {
    UnkMeshKey_l770624* keys;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];
};
static_assert(sizeof(UnkMeshEntry_l770624) == 0x28, "layout");

struct UnkMeshGroups_l770624 {
    u8 pad_0x0[0x310];
    UnkMeshEntry_l770624* values;  // 0x310
    CStrId* keys;
    u32 count;
};

// The named table an emitter fills from the mesh's entry.
struct UnkEmitterTable_l770624 {
    CStrId name;
    u32 field_0x8;
    f32 scale;
};

struct UnkEmitter_l770624 {
    u8 pad_0x0[0x18];
    u8 source[0x28];  // 0x18
    s32 state;        // 0x40
    base::CountedRef ref;  // 0x48
    u32 field_0x50;
    f32 scale;  // 0x54
    UnkEmitterTable_l770624 table;  // 0x58

    UnkNamedObj_l770624* Get() {
        if (state == 1) {
            {
                UnkRefPtr taken = fn_710023b580(source);
                fn_7100234f78(&ref, reinterpret_cast<const base::CountedRef*>(&taken));
            }
            state = 2;
        }
        auto* handle = static_cast<UnkNamedHandle_l770624*>(ref.ptr);
        return handle ? handle->object : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkEmitter_l770624, table) == 0x58, "layout");

struct UnkLife_l770624;
struct UnkLifeVtable_l770624 {
    u8 pad_0x0[0x180];
    void (*vf_0x180)(UnkLife_l770624* self, bool, bool);
};
struct UnkLife_l770624 {
    const UnkLifeVtable_l770624* vtable;
    u8 pad_0x8[0x198 - 0x8];
    u8 listeners[8];  // 0x198
};

struct UnkCentralAI_l770624 : ReflectedObject {
    u8 pad_0x8[0x147d0 - sizeof(ReflectedObject)];
    bool field_0x147d0;
};
static_assert(__builtin_offsetof(UnkCentralAI_l770624, field_0x147d0) == 0x147d0, "layout");

struct UnkActor_l770624 {
    u8 pad_0x0[0x1b8];
    UnkLife_l770624* life;  // 0x1b8
    u8 pad_0x1c0[0x220 - 0x1c0];
    void* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    std::atomic<ReflectedObject*> ai;  // 0x240
    ReflectedObject* AI() const { return ai.load(std::memory_order_relaxed); }
};

struct UnkUnitState_l770624 {
    u8 pad_0x0[0x10];
    u32 id;
};

struct UnkUnit_l770624;
struct UnkUnitVtable_l770624 {
    u8 pad_0x0[0x128];
    void (*vf_0x128)(UnkUnit_l770624* self);
};

struct UnkUnit_l770624 {
    const UnkUnitVtable_l770624* vtable;
    u8 pad_0x8[0x40 - 0x8];
    UnkUnitState_l770624* current;  // 0x40
    u8 pad_0x48[0x3f0 - 0x48];
    u32 mode;  // 0x3f0
    u8 pad_0x3f4[0x438 - 0x3f4];
    UnkResolvedLink<UnkActor_l770624> actor;  // 0x438
    u8 pad_0x478[0x540 - 0x478];
    UnkResolvedLink<UnkActor_l770624> spawn_point;  // 0x540
    u8 pad_0x580[0x610 - 0x580];
    UnkEmitter_l770624** emitters;  // 0x610
    u32 emitter_count;
    u8 pad_0x61c[0x6d0 - 0x61c];
    bool field_0x6d0;
    u8 pad_0x6d1[0x708 - 0x6d1];
    UnkLinkList* listening;  // 0x708

    u32 StateId() const { return current ? current->id : 8; }

    void Listen(UnkLife_l770624* life) {
        if (listening) {
            fn_71002aeb9c(listening, &listening);
            listening = nullptr;
        }
        UnkLinkList* list = reinterpret_cast<UnkLinkList*>(life->listeners);
        listening = list;
        fn_71002af070(list, &listening);
    }

    void DisableAI() {
        UnkActor_l770624* target = actor.Resolve()->target;
        if (target->AI())
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(target->AI()), false);
    }
};
static_assert(__builtin_offsetof(UnkUnit_l770624, actor) == 0x438, "layout");
static_assert(__builtin_offsetof(UnkUnit_l770624, spawn_point) == 0x540, "layout");
static_assert(__builtin_offsetof(UnkUnit_l770624, emitters) == 0x610, "layout");
static_assert(__builtin_offsetof(UnkUnit_l770624, listening) == 0x708, "layout");

static const u64 kTrack_l770624 = 0xf4061ff25a2163d6;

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
static inline UnkMeshEntry_l770624* FindEntry(UnkMeshGroups_l770624* mesh, const CStrId& name) {
    UnkMeshEntry_l770624* slot = UnkParallelFindSlot(mesh, name);
    return slot != &mesh->values[mesh->count] ? slot : nullptr;
}

// `object` as the central unit's AI, or null when it is of another class.
static inline UnkCentralAI_l770624* CastToCentralAI(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71004030f4()) ? static_cast<UnkCentralAI_l770624*>(object)
                                                                         : nullptr;
}

static inline bool IsCentralAI(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71004030f4());
}

static inline UnkSpawnRegistered_ovb0065* SpawnOf(void* object) {
    return object ? fn_7100360044(object) : nullptr;
}

void fn_7100770624(UnkUnit_l770624* self) {
    fn_7100771064(reinterpret_cast<UnkComponent_l771064*>(self));

    for (UnkEmitter_l770624 **it = self->emitters, **end = it + self->emitter_count; it != end; ++it) {
        auto* mesh = reinterpret_cast<UnkMeshGroups_l770624*>(NavMeshManager()->navmesh);
        UnkNamedObj_l770624* object = (*it)->Get();
        if (!mesh || !object)
            continue;
        if (UnkMeshEntry_l770624* entry = FindEntry(mesh, (*it)->Get()->name)) {
            UnkEmitter_l770624* emitter = *it;
            emitter->table.name = emitter->Get()->name;
            (*it)->table.field_0x8 = (*it)->field_0x50;
            fn_71002b24d0(reinterpret_cast<UnkScaled370_b66a2*>(&(*it)->table), (*it)->scale);
            for (UnkMeshKey_l770624 *key = entry->keys, *last = key + entry->count; key != last; ++key)
                fn_71002b26fc(reinterpret_cast<UnkHashTable*>(&(*it)->table), key->id, key->kind);
        }
    }

    if (self->spawn_point.Target()) {
        if (UnkSpawnRegistered_ovb0065* spawn = SpawnOf(self->spawn_point.Target()))
            fn_7101126af4(reinterpret_cast<CSpawnPointComponent*>(spawn));
    }

    switch (self->mode) {
    case 0:
    case 2:
        if (UnkActor_l770624* actor = self->actor.Target()) {
            self->Listen(actor->life);
            self->DisableAI();
        }
        break;
    case 1:
        if (UnkActor_l770624* actor = self->actor.Target()) {
            if (void* animation = actor->animation)
                UnkSendAction(animation, 0x7531238cb72381d8, kTrack_l770624, 2, g_action_blend_time_default,
                              g_anim_time_ref_end, base::global::timeline::AllLayers().bits);
            self->DisableAI();
        }
        break;
    }

    if (self->mode == 2) {
        if (UnkActor_l770624* actor = self->actor.Target()) {
            if (void* animation = actor->animation)
                UnkSendAction(animation, StringCrc64("prespawn", 8), kTrack_l770624, 0,
                              base::global::timeline::AllLayers().bits);
        }
    }

    fn_7100771358(reinterpret_cast<UnkUnit_l771358*>(self));
    if (self->StateId() == 1 && self->field_0x6d0)
        self->vtable->vf_0x128(self);
    if (self->StateId() < 5)
        return;

    if (UnkActor_l770624* actor = self->actor.Target()) {
        if (IsCentralAI(actor->AI()))
            CastToCentralAI(self->actor.Resolve()->target->AI())->field_0x147d0 = true;
        if (UnkLife_l770624* life = self->actor.Target()->life)
            life->vtable->vf_0x180(life, false, false);
        if (void* animation = self->actor.Target()->animation)
            UnkSendAction(animation, 0xbdd72151748e5a82, kTrack_l770624, 2, g_action_blend_time_zero,
                          g_anim_time_ref_end, base::global::timeline::AllLayers().bits);
    }
}
