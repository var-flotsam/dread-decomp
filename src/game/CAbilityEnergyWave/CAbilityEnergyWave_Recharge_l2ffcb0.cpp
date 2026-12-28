// CAbilityEnergyWave unit: decides whether the special energy may recharge. Unless it is already
// blocked (+0x49), the owner's state, its tracks, its melee, the player part and the multi-lockon ability can
// block it; when nothing does the HUD is told to recharge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassMakingNoiseTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkPlayerPart_b62a3;
struct UnkHud_ovb0017;
bool fn_710083eb28(UnkPlayerPart_b62a3*);
void CHUD_SendAeionRechargeIfNotFull(UnkHud_ovb0017* self);
CAbility* fn_7100300d8c(CAbilityComponent* self, const CStrId* id);

// The special energy component behind the component's handle: its recharge block flag.
struct UnkSpecialEnergyFlag_l2ffcb0 {
    u8 pad_0x0[0x49];
    bool blocked;  // 0x49
};

// The owner's tracked entry (+0x1f8).
struct UnkTracked_l2ffcb0 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x118 - 0xfa];
    f32 field_0x118;
};

// The owner's player part (+0x2a8).
struct UnkPlayerPart_l2ffcb0 {
    u8 pad_0x0[0x174];
    f32 field_0x174;
    bool field_0x178;
    u8 pad_0x179[0x3];
    f32 field_0x17c;

    bool IsBusy() {
        if (field_0x178 || fn_710083eb28(reinterpret_cast<UnkPlayerPart_b62a3*>(this)))
            return true;
        return field_0x178 && field_0x17c >= field_0x174;
    }
};

struct UnkWeakTargetView_l2ffcb0 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
};

struct UnkTunableView_l2ffcb0 {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

static inline UnkActor* Owner(const CAbilityComponent* self) {
    return self->Owner<UnkActor>();
}

// Whether the owner's tracked entry is past its limit and flagged, or the part at +0x208 answers.
static inline bool TrackedBlocks(const CAbilityComponent* self) {
    UnkTracked_l2ffcb0* tracked = static_cast<UnkTracked_l2ffcb0*>(Owner(self)->field_0x1f8);
    if (!tracked)
        return false;
    f32 limit = Owner(self)->field_0x210 ? 50.0f : 0.1f;
    return tracked->field_0x118 > limit &&
           (!tracked->field_0xf9 ||
            (Owner(self)->field_0x208 && fn_71009e75e8(static_cast<UnkFlagged*>(Owner(self)->field_0x208))));
}

// Whether the ability is active (state 6): in state 7 the state holder's counts, and without one it is not.
static inline bool IsActive(const CAbility* ability) {
    s32 state = ability->state;
    if (state == 7) {
        if (!ability->state_holder)
            return false;
        state = ability->state_holder->state;
    }
    return state == 6;
}

// Whether the multi-lockon ability is charged, or active when it does not charge.
static inline bool LockonBlocks(CAbilityComponent* self) {
    CAbility* lockon = fn_7100300d8c(self, &fn_71003182d8());
    if (!lockon)
        return false;
    if (lockon->Virtual<bool>(0xa8))
        return self->timer >= reinterpret_cast<UnkTunableView_l2ffcb0*>(&g_tunable_ability_multi_lockon)->field_0x54;
    return IsActive(lockon);
}

static inline bool IsRechargeBlocked(CAbilityComponent* self) {
    if (TrackedBlocks(self))
        return true;
    if (Owner(self)->field_0x220 && fn_710117b348(static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220),
                                                  CCharClassMakingNoiseTrack::refl_GetClass()))
        return true;
    if (Owner(self)->field_0x2f8 && fn_710092b604(static_cast<UnkMeleeComponent*>(Owner(self)->field_0x2f8)))
        return true;
    if (!Owner(self)->field_0x210) {
        UnkWeakTargetView_l2ffcb0* target =
            reinterpret_cast<UnkWeakTargetView_l2ffcb0*>(fn_7100302014(Owner(self)));
        if (target && target->field_0x58 <= 0.0f)
            return true;
    }
    UnkPlayerPart_l2ffcb0* part = static_cast<UnkPlayerPart_l2ffcb0*>(Owner(self)->field_0x2a8);
    bool busy = part && part->IsBusy();
    bool lockon = LockonBlocks(self);
    return busy || lockon;
}

void fn_71002ffcb0(CAbilityComponent* self) {
    UnkSpecialEnergyFlag_l2ffcb0* energy = nullptr;
    if (self->special_energy)
        energy = reinterpret_cast<UnkSpecialEnergyFlag_l2ffcb0*>(self->special_energy->target);
    if (energy->blocked)
        return;
    if (IsRechargeBlocked(self)) {
        energy->blocked = true;
    } else {
        UnkIngameMenu* menu = fn_7100deac84(g_unk_7101d47310);
        if (menu->field_0x2d0)
            CHUD_SendAeionRechargeIfNotFull(reinterpret_cast<UnkHud_ovb0017*>(menu->field_0x2d0));
        energy->blocked = false;
    }
}
