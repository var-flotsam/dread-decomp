// CLogicLookAtPlayerComponent unit (tools/tu_map.py, unit 1400): the update. Turns the owner's look-at control
// toward the player, or back toward the owner after a delay while the player is gone or cloaked, and aims it at
// the bone the component names (a default one when it names none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CComponent.h"
#include "game/UnkAbility.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU399.h"
#include "game/animtree/CBoneControl.h"
#include "game/animtree/CLookAtPosControl.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::CClass;

// The key the look-at control is registered under, and the bone it aims at by default.
extern u64 g_unk_7172735a20 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172735a28 __attribute__((visibility("hidden")));

// The owner's look-at control.
struct UnkLookAtControl_l911ac0 {
    virtual const CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
};

// An ability with a state; while the state is 7 its sub-object's state counts.
struct UnkAbilitySubState_l911ac0 {
    u8 pad_0x0[0x10];
    s32 state;
};
struct UnkCloakAbility_l911ac0 : UnkAbility {
    u8 pad_0x8[0x18];
    UnkAbilitySubState_l911ac0* sub;
    u8 pad_0x28[0x8c];
    s32 state;

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};
static_assert(__builtin_offsetof(UnkCloakAbility_l911ac0, state) == 0xb4, "layout");

struct UnkLookAtRegistryOwner_l911ac0 {
    u8 pad_0x0[0x40];
    void* registry;
};

// An actor as this function reads it: two coordinates, the look-at registry's owner and the ability set.
struct UnkLookAtActor_l911ac0 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0x1c8];
    UnkLookAtRegistryOwner_l911ac0* controls;  // 0x220
    u8 pad_0x228[0xb8];
    UnkAbilitySet* abilities;  // 0x2e0

    f32 X() const { return x; }
    f32 Y() const { return y; }
};
static_assert(__builtin_offsetof(UnkLookAtActor_l911ac0, abilities) == 0x2e0, "layout");

struct UnkLookAtDef_l911ac0 {
    u8 pad_0x0[0x58];
    CStrId bone;
};

struct UnkLogicLookAtPlayer_l911ac0 {
    void* vtable;
    u8 pad_0x8[0x28];
    UnkLookAtActor_l911ac0* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkLookAtDef_l911ac0* def;  // 0x40
    f32 timer;                  // 0x48
    f32 delay;                  // 0x4c
    CVector3D target;           // 0x50
};
static_assert(__builtin_offsetof(UnkLogicLookAtPlayer_l911ac0, target) == 0x50, "layout");

static inline UnkLookAtActor_l911ac0* Player() {
    return reinterpret_cast<UnkLookAtActor_l911ac0*>(fn_7100dec788(g_unk_7101d47310));
}

// The player's optic camouflage ability, null when there is none.
static inline UnkCloakAbility_l911ac0* PlayerCloak() {
    UnkLookAtActor_l911ac0* player = Player();
    if (!player || !player->abilities)
        return nullptr;
    UnkAbility* ability = fn_71003012f8(player->abilities, fn_7100323590());
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->vf_0x0(), fn_7100320270()) ? static_cast<UnkCloakAbility_l911ac0*>(ability)
                                                              : nullptr;
}

// Whether the player's optic camouflage is on.
static inline bool IsPlayerCloaked() {
    UnkCloakAbility_l911ac0* cloak = PlayerCloak();
    return cloak && cloak->GetState() == 6;
}

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

// Moves `value` toward `target` by at most `step`.
inline void Approach_l911ac0(f32& value, const f32& target, f32 step) {
    if (target > value)
        value = Min(target, value + step);
    else
        value = Max(target, value - step);
}

void fn_7100911ac0(UnkLogicLookAtPlayer_l911ac0* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    UnkLookAtControl_l911ac0* control = reinterpret_cast<UnkLookAtControl_l911ac0*>(
        fn_71002d57ac(self->owner->controls->registry, &g_unk_7172735a20));
    if (control && !fn_710009d50c(control->GetClass(), fn_71002e6474()))
        control = nullptr;

    CStrId bone;
    bool cloaked = IsPlayerCloaked();
    if (self->def->bone.data != &g_string_pool->empty)
        bone = self->def->bone;
    else
        bone = g_unk_7172735a28;

    if (control) {
        bool lost = cloaked | (Player() == nullptr);
        if (!lost) {
            Approach_l911ac0(self->target.x, Player()->X(), dt * 1000.0f);
            Approach_l911ac0(self->target.y, Player()->Y(), dt * 1000.0f);
            self->timer = 0.0f;
        } else if (self->timer >= self->delay) {
            UnkLookAtActor_l911ac0* owner = self->owner;
            f32 step = dt * 600.0f;
            Approach_l911ac0(self->target.x, owner->X(), step);
            Approach_l911ac0(self->target.y, owner->Y(), step);
            self->target.z = 0.0f;
        } else {
            self->timer += dt;
        }
        CLookAtPosControl_SetTargetPos(reinterpret_cast<UnkLookAtPosControl_b69*>(control), self->target, -1.0f);
        fn_71002e288c(reinterpret_cast<UnkLookAt_l3fd194*>(control), bone.data->Key());
        control->vf_0x78();
    }
}
