// CShockWavePoolComponent's unit (1506): the wave reaches the player's actor. It drains the special energy,
// blocks the abilities for a while, sends the actor a damage request unless it is speed-boosting or
// shinesparking, and ends its optic camouflage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCentralUnitCannonBeamMovementComponent.h"
#include "game/CFXComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::CClass;

struct UnkShockWavePool_l9f7774;
struct UnkShockWavePoolAdd_ovb0069;
struct UnkEnergy_b0164;
struct UnkOwner;

extern const u64 g_unk_710164b4b8;

u64 fn_7101139134(u32 index);
void CShockWavePoolComponent_AddActor(UnkShockWavePoolAdd_ovb0069* self, UnkOwner* actor);

// The components registered under one index, as a list.
struct UnkPoolPlayer_l9f787c {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkPoolPlayerNode_l9f787c {
    UnkPoolPlayer_l9f787c* player;
    UnkPoolPlayerNode_l9f787c* next;
};

struct UnkPoolPlayerList_l9f787c {
    u8 pad_0x0[0x8];
    u32 count;                        // 0x8
    UnkPoolPlayerNode_l9f787c* head;  // 0x10
};

// The actor's life component, where the wave's drain is kept.
struct UnkPoolLife_l9f787c {
    u8 pad_0x0[0x338];
    f32 drain;  // 0x338
};

// A damage request.
struct UnkPoolDamage_l9f787c {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* owner;   // 0x10
    u8 pad_0x18[0x11];
    bool timed;       // 0x29
    bool field_0x2a;  // 0x2a
    f32 time;         // 0x2c
    u8 pad_0x30[0xd0];

    explicit UnkPoolDamage_l9f787c(const UnkWeaponDamage_ovb0054* damage) {
        fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this));
        fn_7100400364(reinterpret_cast<UnkWeaponDamage_ovb0054*>(this), damage);
    }
    ~UnkPoolDamage_l9f787c() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkPoolDamage_l9f787c) == 0x100, "request layout");

// What takes the request (vtable slot 0x188).
struct UnkPoolDamageTarget_l9f787c {
    void** vtable;

    u32 vf_0x188(UnkPoolDamage_l9f787c* request) {
        return reinterpret_cast<u32 (*)(UnkPoolDamageTarget_l9f787c*, UnkPoolDamage_l9f787c*)>(
            vtable[0x188 / 8])(this, request);
    }
};

struct UnkShockWavePool_l9f787c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x10];
    u8 damage[0xf8];    // 0x48, a damage request to copy
    f32 damage_amount;  // 0x140
    u8 pad_0x144[0x84];
    WeakHandle* source;  // 0x1c8
    u8 pad_0x1d0[0x14];
    bool ends_camouflage;  // 0x1e4
    f32 camouflage_cost;   // 0x1e8
    u8 pad_0x1ec[0xc];
    bool drains_special_energy;  // 0x1f8
    f32 special_energy_drain;    // 0x1fc
    bool blocks_abilities;       // 0x200
    f32 blocked_time;            // 0x204
    u8 pad_0x208[0x3c];
    bool timed;    // 0x244
    f32 hit_time;  // 0x248
    u8 pad_0x24c[0x58];
    bool special_energy_drained;  // 0x2a4
    bool abilities_blocked;       // 0x2a5
    u8 pad_0x2a6[0x7a];
    f32 timer;   // 0x320
    bool taken;  // 0x324

    // Whether the wave can hit the actor (vtable slot 0x178).
    bool CanHitActor(UnkActor* actor, const base::math::Vector3* dir, bool force) {
        return reinterpret_cast<bool (*)(UnkShockWavePool_l9f787c*, UnkActor*, const base::math::Vector3*, bool)>(
            vtable[0x178 / 8])(this, actor, dir, force);
    }
};
static_assert(__builtin_offsetof(UnkShockWavePool_l9f787c, damage_amount) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f787c, source) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f787c, timed) == 0x244, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f787c, special_energy_drained) == 0x2a4, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f787c, timer) == 0x320, "layout");

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

template <const CClass* (*GetClass)()>
static inline CAbility* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    CAbility* ability = reinterpret_cast<CAbility*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->GetClass(), GetClass()) ? ability : nullptr;
}

static inline bool InState6(const CAbility* ability) {
    return ability && ability->State() == 6;
}

// True while the actor is speed-boosting or shinesparking (either ability in state 6).
static inline bool IsBoosting(const UnkActor* actor) {
    UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(actor->field_0x2e0);
    if (!abilities)
        return false;
    CAbility* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    CAbility* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

// Takes the player's special energy, once, with an effect in the direction the wave came from.
static inline void DrainSpecialEnergy(UnkShockWavePool_l9f787c* self, UnkActor* actor) {
    UnkEnergy_b0164* energy = fn_7100df55c8(g_unk_7101d47310);
    if (!energy)
        return;
    CVector3D away = Normalized(Position(actor) - Position(self->owner));
    if (!fn_7100a1feac(reinterpret_cast<UnkTarget429*>(energy), self->special_energy_drain))
        return;
    self->special_energy_drained = true;
    if (void* fx = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))->field_0x280)
        fn_71011531cc(static_cast<UnkFXComponent_b0052*>(fx), 1, &away, 0.1f);
    fn_7100d7c828(actor, &g_unk_710164b4b8, false);
}

static inline void AddActor(UnkShockWavePool_l9f787c* self, UnkActor* actor) {
    CShockWavePoolComponent_AddActor(reinterpret_cast<UnkShockWavePoolAdd_ovb0069*>(self),
                                     reinterpret_cast<UnkOwner*>(actor));
}

// Sends the actor's damage target a request made from the wave's own.
static inline void SendDamage(UnkShockWavePool_l9f787c* self, UnkActor* actor) {
    UnkPoolDamageTarget_l9f787c* target = static_cast<UnkPoolDamageTarget_l9f787c*>(actor->field_0x1b8);
    if (!target || IsBoosting(actor))
        return;
    UnkPoolDamage_l9f787c request(reinterpret_cast<const UnkWeaponDamage_ovb0054*>(self->damage));
    request.field_0x2a = false;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    AssignRef(&request.owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(fn_7100d7c990(self->owner))));
    request.timed = true;
    request.time = self->hit_time;
    if (target->vf_0x188(&request)) {
        AddActor(self, actor);
        if (self->timed) {
            self->timer = self->hit_time;
            self->taken = true;
            if (actor->field_0x1c0)
                fn_710116a168(actor->field_0x1c0, self->owner->field_0x30);
        }
    }
}

// Ends the actor's optic camouflage and takes the energy that costs.
static inline void EndCamouflage(UnkShockWavePool_l9f787c* self, UnkActor* actor) {
    UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(actor->field_0x2e0);
    if (!abilities)
        return;
    CAbility* camouflage = FindAbility<fn_7100320270>(abilities, fn_7100323590());
    if (!InState6(camouflage))
        return;
    camouflage->Virtual(0xa0, true);
    fn_710030171c(static_cast<CAbilityComponent*>(actor->field_0x2e0), self->camouflage_cost);
    if (self->damage_amount <= 0.0f)
        AddActor(self, actor);
}

void fn_71009f787c(UnkShockWavePool_l9f7774* pool, const base::math::Vector3* dir) {
    UnkShockWavePool_l9f787c* self = reinterpret_cast<UnkShockWavePool_l9f787c*>(pool);
    UnkPoolPlayerList_l9f787c* players = reinterpret_cast<UnkPoolPlayerList_l9f787c*>(fn_7101139134(1));
    if (!players->count)
        return;
    UnkPoolPlayer_l9f787c* player = players->head->player;
    UnkActor* actor = player ? player->actor : nullptr;
    if (actor == (self->source ? reinterpret_cast<UnkActor*>(self->source->target) : nullptr))
        return;
    if (self->CanHitActor(actor, dir, false)) {
        if (self->drains_special_energy && !self->special_energy_drained &&
            fn_7100dec788(g_unk_7101d47310) == reinterpret_cast<UnkPlayer*>(actor)) {
            DrainSpecialEnergy(self, actor);
            if (self->blocks_abilities && !self->abilities_blocked) {
                if (void* abilities = fn_7100df5440(g_unk_7101d47310)) {
                    fn_7100301a08(static_cast<CAbilityComponent*>(abilities), self->blocked_time);
                    self->abilities_blocked = true;
                }
            }
        }
        if (self->damage_amount > 0.0f)
            SendDamage(self, actor);
        if (self->ends_camouflage)
            EndCamouflage(self, actor);
    } else if (self->timed) {
        bool hits = self->CanHitActor(actor, dir, true);
        if (!hits && self->taken) {
            UnkPoolLife_l9f787c* life = reinterpret_cast<UnkPoolLife_l9f787c*>(actor->field_0x1c0);
            if (life && life->drain > 0.001f)
                fn_710116a170(life, self->owner->field_0x30);
            self->timer = 0.0f;
        }
        self->taken = hits;
    }
}
