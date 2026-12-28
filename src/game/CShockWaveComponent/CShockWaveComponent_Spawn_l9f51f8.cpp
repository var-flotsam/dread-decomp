// CShockWaveComponent's unit: spawns the shock wave's actor (the definition at +0x1b0); when it is an entity,
// links it to the owner's target, hands the description to its component and plays the effect (+0x150) at the
// spawned actor's place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/CDrop.h"
#include "game/CLifeComponent.h"
#include "game/CShockWaveComponent.h"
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

struct UnkWaveDefName_l9f51f8 {
    u8 pad_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkWaveDefType_l9f51f8 {
    u32 id;
};

struct UnkWaveDesc_l9f51f8 {
    u8 pad_0x0[0x150];
    CStrId effect;  // 0x150
    u8 pad_0x158[0x58];
    CStrId actor_def;  // 0x1b0
};

struct UnkWaveSpawned_l9f51f8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkWaveObject_l9f51f8 {
    u8 pad_0x0[0x60];
    u8 part[0x8];  // 0x60: an UnkBreakablePart
};

struct UnkWaveLink_l9f51f8 {
    u8 pad_0x0[0x10];
    UnkWaveObject_l9f51f8* object;  // 0x10
};

struct UnkWaveHolder_l9f51f8 {
    u8 pad_0x0[0x48];
    UnkWaveLink_l9f51f8* link;  // 0x48
};

struct UnkWaveOwner_l9f51f8 {
    u8 pad_0x0[0x1b8];
    UnkWaveHolder_l9f51f8* holder;  // 0x1b8
};

struct UnkWaveTarget_l9f51f8 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkWaveUser_l9f51f8 {
    void** vtable;

    void SetSource(UnkShockWaveDesc_l4697e8* source) {
        reinterpret_cast<void (*)(UnkWaveUser_l9f51f8*, UnkShockWaveDesc_l4697e8*)>(vtable[0x168 / 8])(this, source);
    }
};

struct UnkSpawnedFx_l9f51f8 {
    u8 pad_0x0[0x108];
    f32 field_0x108;
    u8 pad_0x10c[0x4e];
    bool field_0x15a;
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline UnkWaveObject_l9f51f8* Linked(UnkWaveHolder_l9f51f8* holder) {
    return holder->link ? holder->link->object : nullptr;
}

// Spawns an actor from the definition `def` names.
static inline ReflectedObject* SpawnActor(CStrId& def) {
    UnkActorDefFactory* factory = g_unk_71726a0220;
    u32 type_id = g_unk_7172a0ba48;
    ++reinterpret_cast<UnkWaveDefName_l9f51f8*>(def.data)->use_count;
    const char* path = reinterpret_cast<UnkWaveDefName_l9f51f8*>(def.data)->text;
    UnkWaveDefType_l9f51f8 type = {type_id};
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
    auto* played = reinterpret_cast<UnkSpawnedFx_l9f51f8*>(fx);
    played->field_0x15a = false;
    played->field_0x108 = 1.0f;
}

ReflectedObject* fn_71009f51f8(UnkShockWaveDesc_l4697e8* desc, UnkActor* owner) {
    UnkWaveDesc_l9f51f8* wave = reinterpret_cast<UnkWaveDesc_l9f51f8*>(desc);
    ReflectedObject* spawned = SpawnActor(wave->actor_def);
    if (!spawned)
        return nullptr;
    if (!fn_710009d50c(spawned->refl_GetDynamicClass(), fn_7100d70c20()))
        return nullptr;

    if (owner) {
        if (UnkWaveHolder_l9f51f8* holder = reinterpret_cast<UnkWaveOwner_l9f51f8*>(owner)->holder) {
            UnkWaveObject_l9f51f8* object = Linked(holder);
            if (!object) {
                fn_710115fe20(reinterpret_cast<UnkLifeHolder*>(holder));
                object = Linked(holder);
            }
            if (object) {
                auto* target = reinterpret_cast<UnkWaveTarget_l9f51f8*>(
                    *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(object->part)));
                if (target && target->field_0x10) {
                    if (void* found = fn_71007c04f0(target->field_0x10))
                        fn_710111b96c(static_cast<UnkSpawnGroupList_ovb0065*>(found),
                                      reinterpret_cast<UnkWeakTarget*>(spawned));
                }
            }
        }
    }

    if (auto* user = static_cast<UnkWaveUser_l9f51f8*>(fn_710048fba4(spawned)))
        user->SetSource(desc);

    if (wave->effect.data == &g_file_path_pool->empty)
        return spawned;
    UnkModelManager* manager = ModelManager();
    Transform& xform = reinterpret_cast<UnkWaveSpawned_l9f51f8*>(spawned)->xform;
    PlayEffect(manager, wave->effect, xform.GetTranslation(), xform.GetAngle(), base::math::Vector3(1.0f, 1.0f, 1.0f));
    return spawned;
}
