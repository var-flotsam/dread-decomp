// CShockWaveComponent's unit (1505): the wave reaches the actors of one kind. For each that it can hit, it
// drains the special energy and blocks the abilities for a while, sends a damage request unless the actor is
// speed-boosting or shinesparking, and ends its optic camouflage.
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
#include "game/UnkTU55.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::CClass;

struct UnkShockWave_l9f44b0;
struct UnkShockWaveComponent_ovb0123;
struct UnkEnergy_b0164;
struct UnkOwner;

extern const u64 g_unk_710164b4b0;

u64 fn_7101139134(u32 index);
s32 fn_710113912c(void* object);
void CShockWaveComponent_AddActor(UnkShockWaveComponent_ovb0123* self, UnkOwner* actor);

// The components registered under one index, as a list.
struct UnkWavePlayer_l9f45e4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkWavePlayerNode_l9f45e4 {
    UnkWavePlayer_l9f45e4* player;
    UnkWavePlayerNode_l9f45e4* next;
};

struct UnkWavePlayerList_l9f45e4 {
    u8 pad_0x0[0x8];
    u32 count;                        // 0x8
    UnkWavePlayerNode_l9f45e4* head;  // 0x10
};

// A damage request.
struct UnkWaveDamage_l9f45e4 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* owner;   // 0x10
    u8 pad_0x18[0x11];
    bool timed;           // 0x29
    bool field_0x2a;      // 0x2a
    f32 time;             // 0x2c
    u8 pad_0x30[0x19];
    bool pushes;          // 0x49
    u8 pad_0x4a[0x2];
    CVector3D direction;  // 0x4c
    u8 pad_0x58[0xa8];

    explicit UnkWaveDamage_l9f45e4(const UnkWeaponDamage_ovb0054* damage) {
        fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this));
        fn_7100400364(reinterpret_cast<UnkWeaponDamage_ovb0054*>(this), damage);
    }
    ~UnkWaveDamage_l9f45e4() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkWaveDamage_l9f45e4) == 0x100, "request layout");

// What takes the request (vtable slot 0x188).
struct UnkWaveDamageTarget_l9f45e4 {
    void** vtable;

    u32 vf_0x188(UnkWaveDamage_l9f45e4* request) {
        return reinterpret_cast<u32 (*)(UnkWaveDamageTarget_l9f45e4*, UnkWaveDamage_l9f45e4*)>(
            vtable[0x188 / 8])(this, request);
    }
};

struct UnkShockWave_l9f45e4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x10];
    u8 damage[0xf8];    // 0x48, a damage request to copy
    f32 damage_amount;  // 0x140
    u8 pad_0x144[0x4];
    bool any_kind;  // 0x148
    u32 kinds;      // 0x14c, a bit for each kind the wave hits
    u8 pad_0x150[0x78];
    WeakHandle* source;  // 0x1c8
    u8 pad_0x1d0[0x14];
    bool ends_camouflage;  // 0x1e4
    f32 camouflage_cost;   // 0x1e8
    u8 pad_0x1ec[0xc];
    bool drains_special_energy;  // 0x1f8
    f32 special_energy_drain;    // 0x1fc
    bool blocks_abilities;       // 0x200
    f32 blocked_time;            // 0x204
    u8 pad_0x208[0x4];
    f32 push;  // 0x20c
    u8 pad_0x210[0x34];
    bool timed;    // 0x244
    f32 hit_time;  // 0x248
    u8 pad_0x24c[0x44];
    bool special_energy_drained;  // 0x290
    bool abilities_blocked;       // 0x291
    u8 pad_0x292[0x6];
    f32 timer;   // 0x298
    bool taken;  // 0x29c

    // Whether the wave can hit the actor (vtable slot 0x178).
    bool CanHitActor(UnkActor* actor, const base::math::Vector3* dir, bool force) {
        return reinterpret_cast<bool (*)(UnkShockWave_l9f45e4*, UnkActor*, const base::math::Vector3*, bool)>(
            vtable[0x178 / 8])(this, actor, dir, force);
    }
};
static_assert(__builtin_offsetof(UnkShockWave_l9f45e4, damage_amount) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkShockWave_l9f45e4, source) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkShockWave_l9f45e4, timed) == 0x244, "layout");
static_assert(__builtin_offsetof(UnkShockWave_l9f45e4, special_energy_drained) == 0x290, "layout");
static_assert(__builtin_offsetof(UnkShockWave_l9f45e4, timer) == 0x298, "layout");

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

// True while either of speed boost and shinespark is in state 6.
static inline bool IsBoosting(UnkAbilitySet* abilities) {
    if (!abilities)
        return false;
    CAbility* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    CAbility* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

// Takes the player's special energy, once, with an effect in the direction the wave came from.
static inline void DrainSpecialEnergy(UnkShockWave_l9f45e4* self, UnkActor* actor) {
    UnkEnergy_b0164* energy = fn_7100df55c8(g_unk_7101d47310);
    if (!energy)
        return;
    CVector3D away = Normalized(Position(actor) - Position(self->owner));
    if (!fn_7100a1feac(reinterpret_cast<UnkTarget429*>(energy), self->special_energy_drain))
        return;
    self->special_energy_drained = true;
    if (void* fx = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))->field_0x280)
        fn_71011531cc(static_cast<UnkFXComponent_b0052*>(fx), 1, &away, 0.1f);
    fn_7100d7c828(actor, &g_unk_710164b4b0, false);
}

static inline void AddActor(UnkShockWave_l9f45e4* self, UnkActor* actor) {
    CShockWaveComponent_AddActor(reinterpret_cast<UnkShockWaveComponent_ovb0123*>(self),
                                 reinterpret_cast<UnkOwner*>(actor));
}

static inline bool IsOfKinds(UnkWavePlayer_l9f45e4* player, u32 kinds) {
    return fn_710113912c(player) & kinds;
}

static inline bool IsNearTenth(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

// Sends the actor's damage target a request made from the wave's own; no damage for a kind the wave does not hit.
static inline void SendDamage(UnkShockWave_l9f45e4* self, u32 kind, UnkWavePlayer_l9f45e4* player, UnkActor* actor) {
    UnkWaveDamageTarget_l9f45e4* target = static_cast<UnkWaveDamageTarget_l9f45e4*>(actor->field_0x1b8);
    if (!target)
        return;
    UnkWaveDamage_l9f45e4 request(reinterpret_cast<const UnkWeaponDamage_ovb0054*>(self->damage));
    request.field_0x2a = false;
    if (kind == 1 && self->timed) {
        if (actor->field_0x1c0)
            fn_710116a168(actor->field_0x1c0, self->owner->field_0x30);
        request.time = self->hit_time;
        request.timed = true;
    }
    if (!IsOfKinds(player, self->kinds))
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    AssignRef(&request.owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(fn_7100d7c990(self->owner))));
    f32 push = self->push;
    f32 pushed = push != 0.0f;
    if (!IsNearTenth(pushed, 0.0f)) {
        request.pushes = true;
        CVector3D direction = {push, 1.0f, 0.0f};
        fn_710007b444(&request.direction, reinterpret_cast<const UnkVec3*>(&direction));
    }
    if (target->vf_0x188(&request)) {
        AddActor(self, actor);
        if (self->timed) {
            self->timer = self->hit_time;
            self->taken = true;
        }
    }
}

// Ends the actor's optic camouflage and takes the energy that costs.
static inline void EndCamouflage(UnkShockWave_l9f45e4* self, UnkActor* actor, UnkAbilitySet* abilities) {
    CAbility* camouflage = FindAbility<fn_7100320270>(abilities, fn_7100323590());
    if (!InState6(camouflage))
        return;
    camouflage->Virtual(0xa0, true);
    fn_710030171c(static_cast<CAbilityComponent*>(actor->field_0x2e0), self->camouflage_cost);
    if (self->damage_amount <= 0.0f)
        AddActor(self, actor);
}

void fn_71009f45e4(UnkShockWave_l9f44b0* wave, u32 kind, const base::math::Vector3* dir) {
    UnkShockWave_l9f45e4* self = reinterpret_cast<UnkShockWave_l9f45e4*>(wave);
    if (!self->any_kind && self->kinds != kind && self->kinds != 7)
        return;
    UnkWavePlayerList_l9f45e4* players = reinterpret_cast<UnkWavePlayerList_l9f45e4*>(fn_7101139134(kind));
    for (UnkWavePlayerNode_l9f45e4* node = players->head; node; node = node->next) {
        UnkWavePlayer_l9f45e4* player = node->player;
        UnkActor* actor = player ? player->actor : nullptr;
        if (actor == (self->source ? reinterpret_cast<UnkActor*>(self->source->target) : nullptr))
            continue;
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
            UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(actor->field_0x2e0);
            if (IsBoosting(abilities))
                continue;
            if (self->damage_amount > 0.0f)
                SendDamage(self, kind, player, actor);
            if (abilities && self->ends_camouflage)
                EndCamouflage(self, actor, abilities);
        } else if (kind == 1 && self->timed) {
            bool hits = self->CanHitActor(actor, dir, true);
            if (!hits && self->taken && actor->field_0x1c0) {
                fn_710116a170(actor->field_0x1c0, self->owner->field_0x30);
                self->timer = 0.0f;
            }
            self->taken = hits;
        }
    }
}
