// CAbilityEnergyWave unit: decides whether the life component's energy may recharge. Unless it is already
// blocked (+0x49), the owner's state, its tracks, its melee, the player part and the multi-lockon ability can
// block it; when nothing does the HUD is told to recharge. Names and layouts are placeholders.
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

// The life component behind the component's handle: its recharge block flag.
struct UnkLifeFlag_l2ffcb0 {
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
};

struct UnkWeakTargetView_l2ffcb0 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
};

struct UnkTunableView_l2ffcb0 {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

void fn_71002ffcb0(CAbilityComponent* self) {
    UnkLifeFlag_l2ffcb0* life = nullptr;
    if (self->life)
        life = reinterpret_cast<UnkLifeFlag_l2ffcb0*>(self->life->target);
    if (life->blocked)
        return;

    UnkActor* owner = self->Owner<UnkActor>();
    if (UnkTracked_l2ffcb0* tracked = static_cast<UnkTracked_l2ffcb0*>(owner->field_0x1f8)) {
        f32 limit = owner->field_0x210 ? 50.0f : 0.1f;
        if (tracked->field_0x118 > limit) {
            if (!tracked->field_0xf9)
                goto blocked;
            if (owner->field_0x208) {
                if (fn_71009e75e8(static_cast<UnkFlagged*>(owner->field_0x208)))
                    goto blocked;
                owner = self->Owner<UnkActor>();
            }
        }
    }
    if (void* animation = owner->field_0x220) {
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(animation), CCharClassMakingNoiseTrack::refl_GetClass()))
            goto blocked;
        owner = self->Owner<UnkActor>();
    }
    if (owner->field_0x2f8) {
        if (fn_710092b604(static_cast<UnkMeleeComponent*>(owner->field_0x2f8)))
            goto blocked;
        owner = self->Owner<UnkActor>();
    }
    if (!owner->field_0x210) {
        UnkWeakTargetView_l2ffcb0* target = reinterpret_cast<UnkWeakTargetView_l2ffcb0*>(fn_7100302014(owner));
        if (target && target->field_0x58 <= 0.0f)
            goto blocked;
    }

    {
        UnkPlayerPart_l2ffcb0* part = static_cast<UnkPlayerPart_l2ffcb0*>(self->Owner<UnkActor>()->field_0x2a8);
        bool full;
        if (!part)
            full = false;
        else if (part->field_0x178 || fn_710083eb28(reinterpret_cast<UnkPlayerPart_b62a3*>(part)))
            full = true;
        else
            full = part->field_0x178 && part->field_0x17c >= part->field_0x174;

        CAbility* lockon = fn_7100300d8c(self, reinterpret_cast<const CStrId*>(fn_71003182d8()));
        bool done;
        if (!lockon)
            done = false;
        else if (lockon->Virtual<bool>(0xa8))
            done = self->timer >= reinterpret_cast<UnkTunableView_l2ffcb0*>(&g_unk_71726af8b0)->field_0x54;
        else
            done = lockon->State() == 6;
        if (!(full | done)) {
            UnkIngameMenu* menu = fn_7100deac84(g_unk_7101d47310);
            if (menu->field_0x2d0)
                CHUD_SendAeionRechargeIfNotFull(reinterpret_cast<UnkHud_ovb0017*>(menu->field_0x2d0));
            life->blocked = false;
            return;
        }
    }
blocked:
    life->blocked = true;
}
