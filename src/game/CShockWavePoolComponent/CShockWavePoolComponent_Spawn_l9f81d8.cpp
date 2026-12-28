// CShockWavePoolComponent's unit: spawns the pool's actor (the definition at +0x1b0); when it is an entity,
// links it to the given actor's target, hands the pool to it and plays the pool's effect (+0x148) at the
// spawned actor's place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CDrop.h"
#include "game/CLifeComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkActorDefFactory;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeType_b52;
struct UnkBreakablePart;
struct UnkBreakableTarget;

struct UnkPoolDefName_l9f81d8 {
    u8 pad_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkPoolDefType_l9f81d8 {
    u32 id;
};

struct UnkShockWavePool_l9f81d8 {
    u8 pad_0x0[0x148];
    CStrId effect;  // 0x148
    u8 pad_0x150[0x60];
    CStrId actor_def;  // 0x1b0
};

struct UnkPoolSpawned_l9f81d8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkPoolObject_l9f81d8 {
    u8 pad_0x0[0x60];
    u8 part[0x8];  // 0x60: an UnkBreakablePart
};

struct UnkPoolLink_l9f81d8 {
    u8 pad_0x0[0x10];
    UnkPoolObject_l9f81d8* object;  // 0x10
};

struct UnkPoolHolder_l9f81d8 {
    u8 pad_0x0[0x48];
    UnkPoolLink_l9f81d8* link;  // 0x48
};

struct UnkPoolActor_l9f81d8 {
    u8 pad_0x0[0x1b8];
    UnkPoolHolder_l9f81d8* holder;  // 0x1b8
};

struct UnkPoolTarget_l9f81d8 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkPoolUser_l9f81d8 {
    void** vtable;

    void SetPool(UnkShockWavePool_l9f81d8* pool) {
        reinterpret_cast<void (*)(UnkPoolUser_l9f81d8*, UnkShockWavePool_l9f81d8*)>(vtable[0x168 / 8])(this, pool);
    }
};

struct UnkSpawnedFx_l9f81d8 {
    u8 pad_0x0[0x108];
    f32 field_0x108;
    u8 pad_0x10c[0x4e];
    bool field_0x15a;
};

UnkPoolUser_l9f81d8* fn_71009f8450(ReflectedObject* spawned);

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline UnkPoolObject_l9f81d8* Linked(UnkPoolHolder_l9f81d8* holder) {
    return holder->link ? holder->link->object : nullptr;
}

// Spawns an actor from the definition `def` names.
static inline ReflectedObject* SpawnActor(CStrId& def) {
    UnkActorDefFactory* factory = g_unk_71726a0220;
    u32 type_id = g_unk_7172a0ba48;
    ++reinterpret_cast<UnkPoolDefName_l9f81d8*>(def.data)->use_count;
    const char* path = reinterpret_cast<UnkPoolDefName_l9f81d8*>(def.data)->text;
    UnkPoolDefType_l9f81d8 type = {type_id};
    return reinterpret_cast<ReflectedObject*>(
        fn_710119438c(factory, path, &def, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

// Plays `effect` once at a place, at its normal speed.
static inline void PlayEffect(UnkModelManager* manager, const CStrId& effect, base::math::Vector3 position,
                              base::math::Vector3 rotation, base::math::Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &effect, false, true);
    if (!fx)
        return;
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->vtable->set_loop(fx, false);
    fx->vtable->set_speed(fx, 1.0f);
    fn_71011a9bb4(manager, fx);
    auto* played = reinterpret_cast<UnkSpawnedFx_l9f81d8*>(fx);
    played->field_0x15a = false;
    played->field_0x108 = 1.0f;
}

ReflectedObject* fn_71009f81d8(UnkShockWavePool_l9f81d8* self, UnkPoolActor_l9f81d8* actor) {
    ReflectedObject* spawned = SpawnActor(self->actor_def);
    if (!spawned)
        return nullptr;
    if (!fn_710009d50c(spawned->refl_GetDynamicClass(), fn_7100d70c20()))
        return nullptr;

    if (actor) {
        if (UnkPoolHolder_l9f81d8* holder = actor->holder) {
            UnkPoolObject_l9f81d8* object = Linked(holder);
            if (!object) {
                fn_710115fe20(reinterpret_cast<UnkLifeHolder*>(holder));
                object = Linked(holder);
            }
            if (object) {
                auto* target = reinterpret_cast<UnkPoolTarget_l9f81d8*>(
                    *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(object->part)));
                if (target && target->field_0x10) {
                    if (void* found = fn_71007c04f0(target->field_0x10))
                        fn_710111b96c(static_cast<UnkSpawnGroupList_ovb0065*>(found), reinterpret_cast<UnkWeakTarget*>(spawned));
                }
            }
        }
    }

    if (UnkPoolUser_l9f81d8* user = fn_71009f8450(spawned))
        user->SetPool(self);

    if (self->effect.data == &g_file_path_pool->empty)
        return spawned;
    UnkModelManager* manager = ModelManager();
    Transform& xform = reinterpret_cast<UnkPoolSpawned_l9f81d8*>(spawned)->xform;
    PlayEffect(manager, self->effect, xform.GetTranslation(), xform.GetAngle(), base::math::Vector3(1.0f, 1.0f, 1.0f));
    return spawned;
}
