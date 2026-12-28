// CAIManager::CTunableAIManager unit (tools/tu_map.py unit 2540): works out whether the player's aim
// camera should take focus and hands the answer to fn_7100dae000.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAnimationComponent.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "reflected/CAutofocusAimCameraCtrl.h"
#include "reflected/CAutofocusAimCameraCtrl/CTunableAutofocusAimCameraCtrl.h"
#include "types.h"

struct UnkPlayer;
struct UnkStruct_710117af10;
struct UnkCls_710117af10;

struct UnkFallMovement_b0025 {
    virtual void vf_0x0();
    bool IsBusy() {
        return reinterpret_cast<bool (*)(UnkFallMovement_b0025*)>((*reinterpret_cast<void***>(this))[0x3b8 / 8])(this);
    }
    u8 unk_0x8[0xf1];
    bool field_0xf9;
};

struct UnkFallPlayer_b0025 {
    u8 unk_0x0[0x208];
    UnkFallMovement_b0025* movement;
    u8 unk_0x210[0x10];
    UnkStruct_710117af10* animation;
};

// Whether the player is in a state where the "fallend" animation could play but its animation
// does not take it (fn_710117af10). The argument is not read.
bool fn_7100dadf20(UnkEmmyRegistry_b55*) {
    auto* player = reinterpret_cast<UnkFallPlayer_b0025*>(fn_7100dec788(g_unk_7101d47310));
    UnkFallMovement_b0025* movement = player->movement;
    if (!movement || movement->field_0xf9 || movement->IsBusy() || fn_71009e12d0(movement))
        return false;
    UnkStruct_710117af10* animation = player->animation;
    base::global::CStrId name("fallend", true);
    return !CAnimationComponent_IsPlayingActionNameContaining(animation, reinterpret_cast<UnkCls_710117af10**>(&name), false);
}

// The player's movement helper at +0x208.
struct UnkAimHelper_ldad7d4 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool field_0xf9;

    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkAimHelper_ldad7d4*)>(vtable[0x3b8 / 8])(this); }
};

struct UnkAimState_ldad7d4 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkAimStateHolder_ldad7d4 {
    u8 pad_0x0[0x50];
    UnkAimState_ldad7d4* state;
};

struct UnkAimPlayer_ldad7d4 {
    u8 pad_0x0[0x208];
    UnkAimHelper_ldad7d4* helper;
    u8 pad_0x210[0xa0];
    UnkAimStateHolder_ldad7d4* field_0x2b0;
};

struct UnkAimMode_ldad7d4 {
    u8 pad_0x0[0x10];
    s32 mode;
};

struct UnkAimContext_ldad7d4 {
    u8 pad_0x0[0x20];
    UnkAimMode_ldad7d4* sub;
    u8 pad_0x28[0x8c];
    s32 mode;
};

struct UnkAimCamera_ldad7d4 {
    u8 pad_0x0[0x1d8];
    f32 distance;
    u8 pad_0x1dc[0x64];
    bool active;
};

struct UnkAimTargetData_ldad7d4 {
    u8 pad_0x0[0x30];
    void* field_0x30;
};

struct UnkAimTarget_ldad7d4 {
    u8 pad_0x0[0x10];
    UnkAimTargetData_ldad7d4* data;
};

#pragma pack(push, 4)
struct UnkAimFocus_ldad7d4 {
    u8 pad_0x0[0x8];
    u32 count;
    UnkAimTarget_ldad7d4* first;
};
#pragma pack(pop)

void fn_7100dae000(UnkAimFocus_ldad7d4* self, bool focus);

static bool IsAiming(UnkAimPlayer_ldad7d4* player) {
    UnkAimStateHolder_ldad7d4* holder = player->field_0x2b0;
    return holder && holder->state && holder->state->state == 2;
}

static bool ShouldFocus(UnkAimFocus_ldad7d4* self) {
    auto* player = reinterpret_cast<UnkAimPlayer_ldad7d4*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return false;

    const auto& tunable =
        reinterpret_cast<const CAutofocusAimCameraCtrl::CTunableAutofocusAimCameraCtrl&>(g_tunable_autofocus_aim_camera_ctrl);
    if (tunable.bForceActivation) {
        UnkAimHelper_ldad7d4* helper = player->helper;
        if (!helper || helper->field_0xf9 || helper->vf_0x3b8() || fn_71009e12d0(helper))
            return false;
        return IsAiming(player);
    }

    auto* context = static_cast<UnkAimContext_ldad7d4*>(fn_7100df5460(g_unk_7101d47310));
    if (!context)
        return false;
    s32 mode = context->mode;
    if (mode == 7) {
        if (!context->sub)
            return false;
        mode = context->sub->mode;
    }
    if (mode != 6 || !IsAiming(player))
        return false;
    if (self->count == 0 || !self->first->data->field_0x30)
        return false;

    CCameraComponent* cameras = fn_7100defcec(g_unk_7101d47310);
    if (cameras) {
        UnkCameraCtrl* ctrl = fn_71010e2080(cameras);
        if (ctrl && fn_710009d50c(ctrl->vf_0x0(), CAutofocusAimCameraCtrl::refl_GetClass())) {
            auto* camera = reinterpret_cast<UnkAimCamera_ldad7d4*>(ctrl);
            if (camera->active &&
                !(camera->distance / tunable.fInterpolationSpeed >= tunable.fInterpolationInterruptFactor))
                return false;
        }
    }
    return fn_7100dadf20(g_unk_71726af0a8);
}

void fn_7100dad7d4(UnkAimFocus_ldad7d4* self) {
    fn_7100dae000(self, ShouldFocus(self));
}
