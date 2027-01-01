// CGunComponent unit (tools/tu_map.py unit 1304): the update of what the player asks the gun for. The actions it
// heard of set the charge, the gun in use and the grapple beam; without input the charge is dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInput.h"
#include "game/CAnimationComponent.h"
#include "game/CGrappleBeamGun.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2689.h"
#include "reflected/CCharClassCantChargeTrack.h"
#include "reflected/CCharClassMaintainSPRTrack.h"
#include "reflected/CGrappleBeamGun/CTunableGrappleBeamGun.h"
#include "reflected/CGunComponent.h"
#include "reflected/CPlayerMovement/CTunablePlayerMovement.h"
#include "types.h"

using base::global::CStrId;

struct CAbilityComponent;
struct UnkGunComponent_l83ce68;
struct UnkGunComponent_ovb0091;
struct UnkGun_l83a034;
using UnkGun_ovb0091 = UnkGunComponent_ovb0091;
void fn_710083a034(UnkGun_l83a034* self, bool on, bool flag);
void fn_710083ae88(UnkGun_ovb0091* self, bool on);
void fn_710083d8f4(UnkGun_ovb0091* self, bool on);
void fn_710083ce68(UnkGunComponent_l83ce68* self, bool select);
void fn_71003018f4(CAbilityComponent* self, const CStrId* id, bool on);
bool fn_71008723fc(void* self, u32 action);  // whether the action is kept away
bool fn_710007fbf8(const base::global::CRntString* self, const char* str);  // whether the string starts with `str`

struct UnkManager {
    u8 pad_0x0[0x110];
    u32 state;  // 0x110
};

struct UnkGunRopeState_l83c17c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkGunRope_l83c17c {
    u8 pad_0x0[0x50];
    UnkGunRopeState_l83c17c* state;  // 0x50
};

struct UnkGunBody_l83c17c {
    u8 pad_0x0[0xf9];
    bool field_0xf9;  // 0xf9
};

struct UnkGunMovement_l83c17c {
    u8 pad_0x0[0x7e4];
    bool field_0x7e4;  // 0x7e4
};

// What decides whether the way of firing may change: only its slot 0x3b0 is called.
struct UnkGunModeLock_l83c17c {
    void** vtable;
    bool IsLocked() { return reinterpret_cast<bool (*)(UnkGunModeLock_l83c17c*)>(vtable[0x3b0 / 8])(this); }
};

// The player as the gun component sees it.
struct UnkGunOwner_l83c17c {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x10];
    UnkGunBody_l83c17c* body;  // 0x1f0
    u8 pad_0x1f8[0x8];
    UnkGunMovement_l83c17c* movement;  // 0x200
    void* samus_movement;              // 0x208
    UnkGunModeLock_l83c17c* mode_lock;  // 0x210
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x88];
    UnkGunRope_l83c17c* rope;  // 0x2b0
    u8 pad_0x2b8[0x28];
    CAbilityComponent* abilities;  // 0x2e0
    u8 pad_0x2e8[0x28];
    bool field_0x310;  // 0x310
};
static_assert(__builtin_offsetof(UnkGunOwner_l83c17c, field_0x310) == 0x310, "UnkGunOwner_l83c17c layout");

// A gun with the slots this file calls.
struct UnkGunWeapon_l83c17c {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18(); virtual void vf_0x20(); virtual void vf_0x28();
    virtual void vf_0x30(); virtual void vf_0x38(); virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual s32 PressFire();    // 0x80
    virtual s32 HoldFire();     // 0x88
    virtual s32 ReleaseFire();  // 0x90
    virtual void Jump();        // 0x98
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8(); virtual void vf_0xc0(); virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void FireCharge(s32 mode, bool cancelled);  // 0xd8
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8(); virtual void vf_0x100(); virtual void vf_0x108();
    virtual void vf_0x110(); virtual void vf_0x118(); virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual bool IsReady();  // 0x140
    u8 pad_0x8[0x18];
    CStrId id;  // 0x20
    u8 pad_0x28[0x184a];
    bool hold_fire;  // 0x1872
};
static_assert(__builtin_offsetof(UnkGunWeapon_l83c17c, hold_fire) == 0x1872, "UnkGunWeapon_l83c17c layout");

struct UnkGunAbilitySource_l83c17c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

// The ability in use (fn_7100df5460), with the slot this file calls.
struct UnkGunAbility_l83c17c {
    void** vtable;
    u8 pad_0x8[0x18];
    UnkGunAbilitySource_l83c17c* source;  // 0x20
    u8 pad_0x28[0x8c];
    s32 kind;  // 0xb4

    bool AllowsSPB() { return reinterpret_cast<bool (*)(UnkGunAbility_l83c17c*)>(vtable[0xa8 / 8])(this); }
};

namespace {

UnkGunOwner_l83c17c* OwnerOf(const CGunComponent* self) {
    return reinterpret_cast<UnkGunOwner_l83c17c*>(self->entity);
}

UnkGunWeapon_l83c17c* PrimaryGun(const CGunComponent* self) {
    return reinterpret_cast<UnkGunWeapon_l83c17c*>(self->primary_gun);
}

// The gun in use.
UnkGunWeapon_l83c17c* GunInUse(const CGunComponent* self) {
    return reinterpret_cast<UnkGunWeapon_l83c17c*>(
        self->*(self->use_primary ? &CGunComponent::primary_gun : &CGunComponent::secondary_gun));
}

UnkSamusGunComponent_b50* AsSamusGun(CGunComponent* self) { return reinterpret_cast<UnkSamusGunComponent_b50*>(self); }

UnkGun_ovb0091* AsGun(CGunComponent* self) { return reinterpret_cast<UnkGun_ovb0091*>(self); }

const CGrappleBeamGun::CTunableGrappleBeamGun& GrappleTunable() {
    return reinterpret_cast<const CGrappleBeamGun::CTunableGrappleBeamGun&>(g_tunable_grapple_beam_gun);
}

const CPlayerMovement::CTunablePlayerMovement& MovementTunable() {
    return reinterpret_cast<const CPlayerMovement::CTunablePlayerMovement&>(g_tunable_player_movement);
}

// The sub-area manager, made on first use.
UnkManager* Manager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Whether the owner hangs on the rope.
bool IsOnRope(const UnkGunOwner_l83c17c* owner) {
    return owner->rope && owner->rope->state && owner->rope->state->kind == 2;
}

// Whether a charge is dropped while there is no input.
bool DropsCharge(const CGunComponent* self) {
    UnkAnimationComponent* animation = OwnerOf(self)->animation;
    const bool ignores_input = animation && fn_710117b348(animation, fn_7100d0d6d8());
    return !self->instant_charge && (OwnerOf(self)->field_0x310 || ignores_input);
}

void ClearCharge(CGunComponent* self) {
    self->charging = false;
    self->charge_time = 0.0f;
    self->charge_shown = false;
    self->instant_charge = false;
    self->instant_charge_time = -1.0f;
    self->instant_charge_from_melee = false;
}

// Ends the charge: fires it when it was long enough, unless it is kept.
void EndCharge(CGunComponent* self) {
    if (!self->charging)
        return;
    self->field_0x131 = false;
    if (self->field_0x188)
        return;
    if (self->charge_time >= self->charge_min_time) {
        if (UnkGunWeapon_l83c17c* gun = GunInUse(self))
            gun->FireCharge(self->mode, false);
    }
    ClearCharge(self);
}

// Whether holding Fire charges the gun.
bool CanCharge(const CGunComponent* self) {
    const UnkGunOwner_l83c17c* owner = OwnerOf(self);
    s32 can = owner && owner->animation && !fn_710117b348(owner->animation, CCharClassCantChargeTrack::refl_GetClass());
    if (!MovementTunable().bWalkingFireEnabled && can)
        can = !OwnerOf(self)->movement->field_0x7e4;
    return can != 0;
}

// Makes the grapple beam the primary gun, now or when it can be done.
void SelectGrapple(CGunComponent* self, const CStrId& grapple) {
    UnkGunWeapon_l83c17c* gun = PrimaryGun(self);
    if (!gun || gun->id == grapple)
        return;
    self->grapple_selection = 2;
    if (self->charge_time < 0.01f && gun->IsReady()) {
        fn_710083f32c(AsSamusGun(self), &grapple, true, true, false);
        return;
    }
    self->pending_gun = grapple;
}

}  // namespace

// Turns back from the grapple beam.
inline void RestoreGun_l83c17c(CGunComponent* self, const CStrId& grapple) {
    UnkGunWeapon_l83c17c* gun = PrimaryGun(self);
    if (!gun)
        return;
    if (self->pending_gun == grapple)
        self->pending_gun = CStrId::Empty();
    else if (self->previous_guns.count != 0 && gun->id == grapple && gun->IsReady())
        fn_710083ad6c(AsSamusGun(self));
}

namespace {

// Whether the action is the one the grapple beam is chosen with.
bool IsGrappleInput(EInputAction action) {
    switch (action) {
    case EInputAction::Walk:
        return GrappleTunable().iSelectionInput == 1;
    case EInputAction::WalkToggle:
        return GrappleTunable().iSelectionInput == 0;
    case EInputAction::OpticCamouflage:
        return GrappleTunable().iSelectionInput == 2;
    default:
        return false;
    }
}

void ToggleGrapple(CGunComponent* self) {
    UnkGunWeapon_l83c17c* gun = PrimaryGun(self);
    if (gun && !(gun->id == GameManagerIdTable().field_0x1240))
        SelectGrapple(self, GameManagerIdTable().field_0x1240);
    else
        RestoreGun_l83c17c(self, GameManagerIdTable().field_0x1240);
}

// Whether the id's text starts with `prefix`; the read is counted.
bool StartsWith(const CStrId& id, const char* prefix) {
    ++id.data->reads;
    return fn_710007fbf8(&id.data->String(), prefix);
}

// Whether the owner may charge the SPB on the rope.
bool CanChargeSPB(const CGunComponent* self) {
    const UnkGunOwner_l83c17c* owner = OwnerOf(self);
    if (!IsOnRope(owner) || !owner->samus_movement || owner->body->field_0xf9 || fn_71009e12d0(owner->samus_movement))
        return false;
    const CStrId& track = *fn_7101177ae8(OwnerOf(self)->animation, 0xf4061ff25a2163d6);
    return StartsWith(track, "sp_") || StartsWith(track, "spb_") || StartsWith(track, "spr_");
}

// How the gun charges: 2 while the ability in use is the SPB, else 1.
s32 ChargeMode(const CGunComponent* self) {
    if (!GunInUse(self))
        return 1;
    auto* ability = static_cast<UnkGunAbility_l83c17c*>(fn_7100df5460(g_unk_7101d47310));
    if (!ability)
        return 1;
    s32 kind = ability->kind;
    if (kind == 7) {
        if (!ability->source)
            return 1;
        kind = ability->source->kind;
    }
    return kind == 6 ? 2 : 1;
}

void UpdateMode(CGunComponent* self) {
    const s32 mode = ChargeMode(self);
    if (self->mode == mode)
        return;
    self->mode = mode;
    fn_7100839b00(reinterpret_cast<char*>(self), true);
}

void TurnSPB(CGunComponent* self) {
    fn_71003018f4(OwnerOf(self)->abilities, &GameManagerIdTable().field_0xf18, true);
    UpdateMode(self);
}

}  // namespace

// CLEANUP(steering): a flag: only the path with a rope without a state keeps the owner, the others read it again
void fn_710083c17c(UnkGun_ovb0091* gun_component) {
    auto* self = reinterpret_cast<CGunComponent*>(gun_component);
    self->last_fire_held = self->fire_held;
    const UnkGunOwner_l83c17c* owner = OwnerOf(self);
    if (!owner || !owner->input || fn_710087238c(owner->input)) {
        if (Manager()->state != 2)
            fn_710083a034(reinterpret_cast<UnkGun_l83a034*>(self), false, true);
        if ((OwnerOf(self)->field_0x310 && !self->instant_charge) || DropsCharge(self))
            EndCharge(self);
        self->instant_charge_from_melee = false;
        self->action_listener.count = 0;
        return;
    }

    bool spb = self->mode != 1;
    owner = OwnerOf(self);
    if (!owner->rope || !owner->rope->state || owner->rope->state->kind != 2 || owner->body->field_0xf9)
        spb = false;
    self->fire_held = GunInUse(self)->hold_fire;

    bool charge = false;
    bool switch_mode = false;
    bool jump = false;
    bool grapple = false;
    for (u32 i = 0; i < self->action_listener.count; ++i) {
        const ActionEvent& event = self->action_listener.items[i];
        switch (event.phase) {
        case 1:
            if (event.action == EInputAction::Jump)
                jump = true;
            if (GrappleTunable().iSelectionMode == 4 && IsGrappleInput(event.action))
                ToggleGrapple(self);
            break;
        case 2:
            switch (event.action) {
            case EInputAction::Fire:
                self->fire_held = true;
                charge = CanCharge(self);
                break;
            case EInputAction::SwitchGunMode:
                if (UnkGunModeLock_l83c17c* lock = OwnerOf(self)->mode_lock) {
                    if (!lock->IsLocked()) {
                        if (UnkInputComponent* input = OwnerOf(self)->input)
                            switch_mode |= !fn_71008723fc(input, static_cast<u32>(EInputAction::MoveX));
                    }
                } else {
                    switch_mode = true;
                }
                break;
            case EInputAction::Aim:
                self->aim_held = true;
                break;
            case EInputAction::Walk:
                grapple = GrappleTunable().iSelectionInput == 1;
                break;
            case EInputAction::WalkToggle:
                grapple = GrappleTunable().iSelectionInput == 0;
                break;
            case EInputAction::OpticCamouflage:
                grapple = GrappleTunable().iSelectionInput == 2;
                break;
            default:
                break;
            }
            break;
        case 3:
            if (event.action == EInputAction::SwitchGunMode)
                switch_mode = false;
            break;
        }
    }

    self->action_listener.count = 0;
    const bool aiming = self->aim_held;
    bool no_rope_state = false;
    if (aiming && !spb) {
        owner = OwnerOf(self);
        no_rope_state = owner->rope && !owner->rope->state;
        spb = CanChargeSPB(self);
    } else if (!aiming) {
        spb = false;
    }
    if (spb) {
        auto* ability = static_cast<UnkGunAbility_l83c17c*>(fn_7100df5460(g_unk_7101d47310));
        if (ability && ability->AllowsSPB())
            TurnSPB(self);
    } else {
        if (!no_rope_state)
            owner = OwnerOf(self);
        fn_71003018f4(owner->abilities, &GameManagerIdTable().field_0xf18, false);
        UpdateMode(self);
    }
    fn_710083ce68(reinterpret_cast<UnkGunComponent_l83ce68*>(self), grapple);

    s32 fired = 0;
    if (UnkGunWeapon_l83c17c* gun = GunInUse(self)) {
        if (self->fire_held) {
            if (self->last_fire_held) {
                fired = gun->HoldFire();
            } else {
                if (OwnerOf(self)->samus_movement)
                    fn_71009eaa88(OwnerOf(self)->samus_movement);
                fired = gun->PressFire();
            }
        } else if (self->last_fire_held) {
            fired = gun->ReleaseFire();
        }
        if (jump)
            gun->Jump();
    }
    if (!self->want_primary && fn_710117b348(OwnerOf(self)->animation, CCharClassMaintainSPRTrack::refl_GetClass()))
        switch_mode = true;
    fn_710083a034(reinterpret_cast<UnkGun_l83a034*>(self), switch_mode, true);
    if (fired == 1)
        fn_710083d27c(AsSamusGun(self), self->use_primary);
    fn_710083ae88(AsGun(self), !self->fire_held && switch_mode);
    if (!self->instant_charge)
        fn_710083d8f4(AsGun(self), charge && fired == 0);
}
