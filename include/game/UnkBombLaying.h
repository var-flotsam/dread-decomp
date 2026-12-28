#pragma once

// Laying a bomb: what the bomb guns (CBombGun, CLineBombGun; in part CPowerBombGun) do alike when they fire. The actor definition named
// by the owner's tweak track, or by the game's own id without such a track, is loaded through the actordef
// factory; when it is an entity with the bomb's movement, the movement is set up from the gun's owner and
// tunables, tied to the floor the owner stands on when it rotates, handed to a boss AI, and the entity gets its timeline key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkBombAimMovement_ovb0078;
struct UnkInventory;
struct UnkScriptCaller;
struct UnkWeakTarget;
void CBombMovement_SetTargetAndCacheAngle(UnkBombAimMovement_ovb0078* self, UnkWeakTarget* target);

struct alignas(8) UnkBombDefType {
    u32 id;
};

// A counted object: its count at +8, released through its vtable's +0x10 slot.
struct UnkBombCounted {
    void** vtable;
    s32 refs;  // 0x8
    u8 pad_0xc[0x4];
    base::reflection::ReflectedObject* target;  // 0x10

    void Release() { reinterpret_cast<void (*)(UnkBombCounted*)>(vtable[0x10 / 8])(this); }
};

struct UnkBombCountedRef {
    UnkBombCounted* ptr;

    UnkBombCountedRef() : ptr(nullptr) {}
    UnkBombCountedRef(const UnkBombCountedRef& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->refs;
    }
    ~UnkBombCountedRef() {
        if (ptr && --ptr->refs == 0)
            ptr->Release();
    }
};

struct UnkBombTargetPair {
    UnkBombCountedRef first;   // 0x0
    UnkBombCountedRef second;  // 0x8
};

struct UnkBombOwnerTargets {
    u8 pad_0x0[0x128];
    UnkBombTargetPair pair;  // 0x128
};

struct UnkBombOwner {
    u8 pad_0x0[0x1e0];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x8];
    UnkBombOwnerTargets* targets;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x48];
    UnkInventory* inventory;  // 0x270
};
static_assert(__builtin_offsetof(UnkBombOwner, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkBombOwner, inventory) == 0x270, "layout");

struct UnkBombLayingGun {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkBombOwner* owner;  // 0x18

    bool vf_0x48() { return reinterpret_cast<bool (*)(UnkBombLayingGun*)>(vtable[0x48 / 8])(this); }
    f32 vf_0x180() { return reinterpret_cast<f32 (*)(UnkBombLayingGun*)>(vtable[0x180 / 8])(this); }
    s32 vf_0x198() { return reinterpret_cast<s32 (*)(UnkBombLayingGun*)>(vtable[0x198 / 8])(this); }
    f32 vf_0x1a0() { return reinterpret_cast<f32 (*)(UnkBombLayingGun*)>(vtable[0x1a0 / 8])(this); }
    f32 vf_0x1a8() { return reinterpret_cast<f32 (*)(UnkBombLayingGun*)>(vtable[0x1a8 / 8])(this); }
};

struct UnkLaidBombMovement {
    void** vtable;
    u8 pad_0x8[0x340];
    u8 request[0xb4];  // 0x348
    s32 field_0x3fc;
    u8 pad_0x400[0x8];
    f32 field_0x408;
    f32 field_0x40c;

    // Works out where the owner lays the bomb.
    void vf_0x2c8(UnkBombOwner* owner, base::math::Vector3* position, base::math::Vector3* rotation) {
        reinterpret_cast<void (*)(UnkLaidBombMovement*, UnkBombOwner*, base::math::Vector3*, base::math::Vector3*)>(
            vtable[0x2c8 / 8])(this, owner, position, rotation);
    }
    void vf_0x290(UnkBombOwner* owner) {
        reinterpret_cast<void (*)(UnkLaidBombMovement*, UnkBombOwner*)>(vtable[0x290 / 8])(this, owner);
    }
};
static_assert(__builtin_offsetof(UnkLaidBombMovement, field_0x40c) == 0x40c, "layout");

void fn_7100ac7db4(UnkLaidBombMovement* self, const char* name, bool flag);

struct UnkBombEntity : base::reflection::ReflectedObject {
    void vf_0xd0(const base::math::Vector3* position, bool flag) {
        reinterpret_cast<void (*)(UnkBombEntity*, const base::math::Vector3*, bool)>(
            (*reinterpret_cast<void***>(this))[0xd0 / 8])(this, position, flag);
    }
    void vf_0xd8(const base::math::Vector3* rotation, bool flag) {
        reinterpret_cast<void (*)(UnkBombEntity*, const base::math::Vector3*, bool)>(
            (*reinterpret_cast<void***>(this))[0xd8 / 8])(this, rotation, flag);
    }
};

struct UnkBombBossAI : base::reflection::ReflectedObject {
    void vf_0x7c0(UnkBombEntity* bomb) {
        reinterpret_cast<void (*)(UnkBombBossAI*, UnkBombEntity*)>((*reinterpret_cast<void***>(this))[0x7c0 / 8])(
            this, bomb);
    }
};

struct UnkBombBossActor {
    u8 pad_0x0[0x240];
    UnkBombBossAI* ai;  // 0x240
};

struct UnkBombBossHolder {
    u8 pad_0x0[0x10];
    UnkBombBossActor* actor;  // 0x10
};

// The manager's instance (g_unk_71726b2398), as far as it is read here.
struct UnkBombBossManager {
    u8 pad_0x0[0x100];
    UnkBombBossHolder* boss;  // 0x100
};

inline u32 BombTargetFlags(base::reflection::ReflectedObject* target) {
    return reinterpret_cast<u32 (*)(base::reflection::ReflectedObject*)>(
        (*reinterpret_cast<void***>(target))[0x58 / 8])(target);
}

// Has the actordef factory load what the id names, counting the read of its text. False when it made
// nothing or something other than an entity.
static inline bool LoadBombDef(UnkActorDefFactory* factory, base::global::CStrId& id, UnkBombDefType& type,
                               UnkBombEntity*& entity) {
    u32 type_id = g_unk_7172a0ba48;
    ++id.data->reads;
    const char* path = reinterpret_cast<const char*>(&id.data->String());
    type.id = type_id;
    auto* object = reinterpret_cast<UnkBombEntity*>(
        fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()))
        return false;
    entity = object;
    return true;
}

// Loads the bomb the tweak track names, or the game's own (Bomb::DefaultId) without a track.
template <class Bomb>
static inline bool LoadBomb(base::global::timeline::CTrack* track, UnkBombEntity*& entity) {
    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkBombDefType type;
    if (track)
        return LoadBombDef(factory, static_cast<typename Bomb::Track*>(track)->sCharClass, type, entity);
    return LoadBombDef(factory, Bomb::DefaultId(), type, entity);
}

// Bomb gives the tweak track's class (Track, TrackClass), the default id (DefaultId), the lookup of the
// entity's movement (FindMovement) and the key the entity's timeline gets (Key). False when nothing was laid.
template <class Bomb>
static inline bool LayBomb(UnkBombLayingGun* self) {
    if (!self->owner || !self->vf_0x48())
        return false;
    UnkTrackQuery query;
    query.cls = Bomb::TrackClass();
    query.result = nullptr;
    query.value = -1.0f;
    if (UnkAnimationComponent* animation = self->owner->animation)
        fn_710117b08c(animation, &query);
    UnkBombEntity* entity;
    if (!LoadBomb<Bomb>(query.result, entity))
        return false;
    auto* movement = reinterpret_cast<UnkLaidBombMovement*>(Bomb::FindMovement(entity));
    if (!movement)
        return true;

    base::math::Vector3 position(0.0f, 0.0f, 0.0f);
    base::math::Vector3 rotation(0.0f, 0.0f, 0.0f);
    movement->vf_0x2c8(self->owner, &position, &rotation);
    entity->vf_0xd0(&position, true);
    entity->vf_0xd8(&rotation, true);
    fn_7100ac7db4(movement, "Bomb", false);
    movement->vf_0x290(self->owner);
    f32 damage = self->vf_0x180();
    fn_71008c1538(reinterpret_cast<UnkRequest*>(movement->request), damage);
    movement->field_0x3fc = self->vf_0x198();
    movement->field_0x408 = self->vf_0x1a0();
    movement->field_0x40c = self->vf_0x1a8();

    UnkBombOwnerTargets* targets = self->owner->targets;
    UnkBombTargetPair pair = targets ? targets->pair : UnkBombTargetPair();
    if (pair.first.ptr) {
        base::reflection::ReflectedObject* target = pair.first.ptr->target;
        if (target && (BombTargetFlags(target) & 0x8000))
            CBombMovement_SetTargetAndCacheAngle(reinterpret_cast<UnkBombAimMovement_ovb0078*>(movement),
                                                 reinterpret_cast<UnkWeakTarget*>(target));
    }

    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    if (UnkBombBossHolder* boss = reinterpret_cast<UnkBombBossManager*>(manager)->boss) {
        if (UnkBombBossActor* actor = boss->actor) {
            if (UnkBombBossAI* ai = actor->ai) {
                if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524()))
                    ai->vf_0x7c0(entity);
            }
        }
    }
    fn_7100d7c828(reinterpret_cast<UnkActor*>(entity), &Bomb::Key(), false);
    return true;
}
