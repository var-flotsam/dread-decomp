// CEnemyLifeComponent's unit (tools/tu_map.py unit 2714): the enemy takes a hit. Works out its damage, asks the AI and
// the frozen component whether they answer it, takes it from the life, then reacts, dies or is told of it. Returns
// what became of the hit: 0 refused, 1 taken, 2 blocked, or what the AI or the frozen component answered.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CFrozenComponent.h"
#include "game/CGrabComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/DamageRequest.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU500.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAIManager/CTunableAIManager.h"
#include "reflected/CCharClassAIComponent.h"
#include "reflected/CCharClassAttackFailTrack.h"
#include "reflected/CCharClassCrazyTrack.h"
#include "reflected/CCharClassEnemyLifeComponent.h"
#include "reflected/CCharClassIgnoreFreezeTrack.h"
#include "reflected/CCharClassIgnoreReactionTrack.h"
#include "reflected/CEnemyLifeComponent.h"
#include "reflected/CEnemyLifeComponent/CTunableEnemyLifeComponent.h"
#include "types.h"

#include <cstdlib>

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

extern CEnemyLifeComponent::CTunableEnemyLifeComponent g_tunable_enemy_life_component;

struct UnkRobotSoldierTable_A2_b69;
struct UnkRequest;
struct UnkCooldownXPart_ovb0088;
struct UnkLifeDamaged_ovb0000;
struct UnkDamageInfo_ovb0000;
struct UnkDamageState_l15b17c;
struct UnkDamageActor_l15b17c;

bool fn_7101158d38(CEnemyLifeComponent* self);
UnkDamageState_l15b17c* fn_710110dac8(UnkDamageActor_l15b17c* actor);
u32 fn_710113d874(void* collision, DamageRequest* hit);
bool fn_710113db48(void* collision, UnkDamageActor_l15b17c* actor);
s32 fn_710113912c(void* object);
void fn_71010ffc20(void* ai);

struct UnkDamageState_l15b17c {
    u8 pad_0x0[0x620];
    u8 field_0x620;
};

struct UnkDamageAI_l15b17c {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x1610 - 0x1350];
    CCharClassAIComponent* definition;  // 0x1610
};

struct UnkDamageGate_l15b17c {
    u8 pad_0x0[0x48];
    bool player_only;  // 0x48: only the player can hurt the owner
};

// The owner, the attacker and the player, as far as this function reads them.
struct UnkDamageActor_l15b17c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    CLifeComponent* life;  // 0x1b8
    u8 pad_0x1c0[0x1e0 - 0x1c0];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x220 - 0x1e8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkDamageAI_l15b17c* ai;  // 0x240
    u8 pad_0x248[0x260 - 0x248];
    void* field_0x260;
    void* team;  // 0x268
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x290 - 0x278];
    UnkDamageGate_l15b17c* gate;  // 0x290
};
static_assert(__builtin_offsetof(UnkDamageActor_l15b17c, ai) == 0x240, "placeholder layout");
static_assert(__builtin_offsetof(UnkDamageActor_l15b17c, gate) == 0x290, "placeholder layout");

// Damage kinds (DamageRequest::field_0xb4).
enum : u32 {
    kDamagePowerBomb = 0x20,
    kDamageFlag0x80 = 0x80,
    kDamageCrazy = 0x100,
    kDamageBreaksIce = 0x40800,
};

// What the hit knows of itself (DamageRequest::field_0x94).
enum : u32 {
    kHitPositionKnown = 0x8,
    kHitDirectionKnown = 0x20,
};

// Calls the virtual function in slot `Slot` of `object`.
template <class R, u32 Slot, class... Args>
static inline R CallVirtual(void* object, Args... args) {
    return reinterpret_cast<R (*)(void*, Args...)>((*reinterpret_cast<void***>(object))[Slot / 8])(object, args...);
}

static inline UnkDamageActor_l15b17c* Owner(CEnemyLifeComponent* self) {
    return reinterpret_cast<UnkDamageActor_l15b17c*>(self->entity);
}

// What a weak handle refers to, or null.
static inline UnkDamageActor_l15b17c* Target(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkDamageActor_l15b17c*>(handle->target) : nullptr;
}

static inline UnkFrostbiteComponent* Frozen(CEnemyLifeComponent* self) {
    return self->frozen ? reinterpret_cast<UnkFrostbiteComponent*>(self->frozen->target) : nullptr;
}

// Whether the hit does damage of one of `kinds`.
static inline bool HasDamage(DamageRequest* hit, u32 kinds) { return hit->field_0xb4 & kinds; }

static inline void SetDamage(DamageRequest* hit, f32 amount) {
    fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), amount);
}

// The vectors are copied word by word, as base::math::Vector3 is.
static inline Vector3& AsVector3(CVector3D& v) { return reinterpret_cast<Vector3&>(v); }

static inline bool IsPlaying(UnkAnimationComponent* animation, const base::reflection::CClass* track) {
    return fn_710117b348(animation, track);
}

static inline UnkPropertyName* PropertyName(CStrId& id) { return reinterpret_cast<UnkPropertyName*>(&id); }

// Stores `value` under `name` in the blackboard section `section` names (unless the blackboard is locked).
template <class T>
static inline void SetSectionValue(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, const T& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(s, name, &v);
        }
    }
}

static inline void GetSectionFloat(CBlackboard* blackboard, const CStrId& section, const void* name, f32* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, name, out);
}

// The item's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    return lo + (hi - lo) * ((f32)((rand() & 0x7fff) * (1.0 / 32767.0)) + 0.0f);
}

static inline UnkManager_71726af468* AIManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// Marks the component as taking damage for as long as it lives.
struct UnkTakingDamage_l15b17c {
    CEnemyLifeComponent* self;

    explicit UnkTakingDamage_l15b17c(CEnemyLifeComponent* self) : self(self) { self->taking_damage = true; }
    ~UnkTakingDamage_l15b17c() { self->taking_damage = false; }
};

u32 fn_710115b17c(CEnemyLifeComponent* self, DamageRequest* hit) {
    if (g_tunable_enemy_life_component.fOverrideDamage > 0.0f)
        SetDamage(hit, g_tunable_enemy_life_component.fOverrideDamage);
    UnkTakingDamage_l15b17c taking(self);

    CBlackboard* blackboard = Owner(self)->ai ? &Owner(self)->ai->blackboard : nullptr;
    if (blackboard)
        SetSectionValue<bool>(blackboard, g_unk_71726b7cb8, PropertyName(GameManagerIdTable().field_0x8e0), true);
    if (self->invulnerable || fn_7101158d38(self))
        return 0;

    UnkDamageActor_l15b17c* player = reinterpret_cast<UnkDamageActor_l15b17c*>(fn_7100dec788(g_unk_7101d47310));
    if (Owner(self)->gate && Owner(self)->gate->player_only && Target(hit->source) != player)
        return 0;
    if (g_unk_71726bc570->field_0xb8 && g_unk_71726bc570->unk_0xb9[2] && g_unk_7101d47310->field_0x498 &&
        CallVirtual<bool, 0x68>(g_unk_7101d47310->field_0x498))
        return 1;
    if (player && player->life && player->life->state == 2)
        return 0;

    f32 factor = 1.0f;
    if (hit->field_0xb4 & kDamageCrazy) {
        UnkAnimationComponent* animation = Owner(self)->animation;
        if (!animation || (!IsPlaying(animation, CCharClassCrazyTrack::refl_GetClass()) &&
                           !IsPlaying(animation, CCharClassAttackFailTrack::refl_GetClass())))
            hit->field_0xb4 &= ~kDamageCrazy;
    }
    if (!Owner(self)->ai || !CallVirtual<bool, 0x2d0>(Owner(self)->ai, hit->field_0xb4, &factor))
        factor = CDamageSourceFactor_GetFactorForDamageFlags(
            reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(&self->enemy_life_def->oDamageSourceFactor), hit->field_0xb4);
    SetDamage(hit, hit->amount * factor);

    CCharClassAIComponent* ai_def = Owner(self)->ai ? Owner(self)->ai->definition : nullptr;
    if (self->enemy_life_def->bShouldDieWithPowerBomb && hit->field_0xb4 & kDamagePowerBomb) {
        SetDamage(hit, self->fCurrentLife);
        hit->field_0xc0 = 0x3f800000;  // 1.0f, both
        hit->field_0xc4 = 0x3f800000;
    } else if ((!ai_def || ai_def->field_0x409) && hit->field_0xb4 & kDamageCrazy) {
        SetDamage(hit, self->fCurrentLife);
    } else if (player && player->inventory && fn_71011428bc(player->inventory, Qid(g_unk_717275a418))) {
        if (hit->field_0x28)
            hit->field_0x28 = false;
        SetDamage(hit, self->fCurrentLife);
    }

    bool can_freeze = true;
    if (UnkDamageActor_l15b17c* attacker = Target(hit->source))
        if (UnkDamageState_l15b17c* state = fn_710110dac8(attacker))
            can_freeze = state->field_0x620 != 0;
    if (Target(hit->source) && Owner(self)->field_0x260) {
        fn_710113d874(Owner(self)->field_0x260, hit);
        if (Target(hit->source) && Target(hit->source)->field_0x260 &&
            fn_710113db48(Target(hit->source)->field_0x260, Owner(self)))
            hit->field_0x28 = true;
    }

    if (ai_def && CallVirtual<bool, 0x50>(ai_def, Owner(self), hit)) {
        if (CallVirtual<bool, 0x58>(ai_def, Owner(self), hit)) {
            UnkFrostbiteComponent* frozen = Frozen(self);
            if (!frozen || !fn_71007f9f20(frozen))
                return 2;
            bool stays_frozen = fn_71007f9fd0(frozen);
            bool cannot_break = !HasDamage(hit, kDamageBreaksIce);
            if (stays_frozen || cannot_break)
                return 2;
        }
        if (Owner(self)->ai)
            if (u32 result = CallVirtual<u32, 0x240>(Owner(self)->ai, hit))
                return result;
    }
    if (Frozen(self)) {
        UnkAnimationComponent* animation = Owner(self)->animation;
        if (animation && !IsPlaying(animation, CCharClassIgnoreFreezeTrack::refl_GetClass()) && can_freeze)
            if (u32 result = CallVirtual<u32, 0x168>(self->frozen->target, hit))
                return result;
    }

    if (hit->field_0x94 & kHitPositionKnown)
        AsVector3(self->last_hit_position) = AsVector3(hit->position);
    if (hit->field_0x94 & kHitDirectionKnown)
        AsVector3(self->last_hit_direction) = AsVector3(hit->field_0x78);
    if (self->state == 2)
        return 0;

    bool react = !hit->field_0x21 && !(self->ignore_reaction_time > 0.0f) && Owner(self)->animation &&
                 !IsPlaying(Owner(self)->animation, CCharClassIgnoreReactionTrack::refl_GetClass());
    bool from_front = true;
    if (UnkDamageActor_l15b17c* attacker = Target(hit->source)) {
        UnkDamageActor_l15b17c* owner = Owner(self);
        f32 attacker_x = attacker->transform.m[0][3];
        f32 owner_x = owner->transform.m[0][3];
        // Behind, by the side the owner is turned to.
        if (owner->transform.GetAngle().y > 0.0f) {
            if (attacker_x < owner_x)
                from_front = false;
        } else if (attacker_x > owner_x) {
            from_front = false;
        }
    }
    bool hostile;
    void* team = Owner(self)->team;
    if (team && Target(hit->source) && Target(hit->source)->team &&
        fn_710113912c(Target(hit->source)->team) == fn_710113912c(team))
        hostile = false;
    else
        hostile = !CallVirtual<bool, 0x1a0>(self);
    if (!from_front && Owner(self)->animation) {
        bool playing = fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(Owner(self)->animation),
                                     reinterpret_cast<void*>(GameManagerIdTable().field_0x23a8.data->Key()), nullptr);
        hostile = hostile && !playing;
        react = react && !playing;
    }
    if (hostile)
        CallVirtual<void, 0x1e0>(self, hit);

    u32 result = CallVirtual<u32, 0x1a8>(self, hit);
    fn_71010ffc20(Owner(self)->ai);
    if (self->fCurrentLife > 0.0f) {
        if (hit->field_0xf4)
            fn_71007f9428(Frozen(self), 3);
        if (react)
            CallVirtual<void, 0x1b0>(self, hit);
    } else if (fn_7101160408(reinterpret_cast<UnkCharacterLife_b0050*>(self))) {
        if (Owner(self)->ai)
            CallVirtual<void, 0x2e0>(Owner(self)->ai, hit);
    } else {
        if (Owner(self)->field_0x260)
            fn_710113da34(static_cast<UnkCooldownXPart_ovb0088*>(Owner(self)->field_0x260), hit);
        CallVirtual<void, 0x1d0>(self, 2, hit);
    }

    switch (result) {
    case 1:
        if (reinterpret_cast<const CAIManager::CTunableAIManager&>(g_tunable_ai_manager).bShowEnemyDamage) {
            fn_7100dab61c(AIManager(), &hit->position, hit->amount, UnkDebugColor_l165f30(1.0f, 0.0f, 0.0f));
        }
        fn_7101160f9c(reinterpret_cast<UnkLifeDamaged_ovb0000*>(self), reinterpret_cast<UnkDamageInfo_ovb0000*>(hit), false);
        if (Owner(self)->ai)
            CallVirtual<void, 0x280>(Owner(self)->ai, hit);
        if (Owner(self)->gate)
            CallVirtual<void, 0x170>(Owner(self)->gate, hit);
        if (blackboard) {
            SetSectionValue<bool>(blackboard, g_unk_71726b7cb8, PropertyName(GameManagerIdTable().field_0x8b8), true);
            f32 damage = 0.0f;
            GetSectionFloat(blackboard, g_unk_71726b7cb8, &GameManagerIdTable().field_0xf80, &damage);
            damage = hit->amount + damage;
            SetSectionValue<f32>(blackboard, g_unk_71726b7cb8, PropertyName(GameManagerIdTable().field_0xf80), damage);
        }
        CallVirtual<void, 0x1e8>(self, hit);
        if (self->damage_sound_time < 0.0f || self->damage_sound_time >= self->damage_sound_interval) {
            self->damage_sound_time = 0.0f;
            self->damage_sound_interval = RandomRange(self->enemy_life_def->fMinTimeBetweenDamageSoundCallback,
                                                      self->enemy_life_def->fMaxTimeBetweenDamageSoundCallback);
            if (Owner(self)->script)
                fn_7100305088(Owner(self)->script, "LaunchDamageSound", g_empty_text);
        }
        if (self->fCurrentLife > 0.0f && hit->field_0xb4 & kDamageFlag0x80)
            CallVirtual<void, 0x4e8>(Owner(self)->ai, hit, false);
        break;
    case 2:
        fn_7101160f9c(reinterpret_cast<UnkLifeDamaged_ovb0000*>(self), reinterpret_cast<UnkDamageInfo_ovb0000*>(hit), true);
        if (self->fCurrentLife > 0.0f && hit->field_0xb4 & kDamageFlag0x80)
            CallVirtual<void, 0x4e8>(Owner(self)->ai, hit, true);
        break;
    }
    return result;
}
