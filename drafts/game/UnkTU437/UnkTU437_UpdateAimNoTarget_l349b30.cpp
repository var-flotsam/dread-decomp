// UnkTU437 (the CAimComponent unit): per-frame aim update with the aim active. Per the aim state's kind it
// steers the angle, sends the animation the "from player" action when the argument allows it, and in state 3
// tells the game manager which way the aimed object lies from the owner. Names and layouts are placeholders.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkAimUpdate_b49;

struct UnkNameData_l349b30 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkNameId_l349b30 {
    UnkNameData_l349b30* data;
};

struct UnkAimPos_l349b30 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

struct UnkAimBusy_l349b30 {
    void** vtable;
    u32 vf_0x520() { return reinterpret_cast<u32 (*)(UnkAimBusy_l349b30*)>(vtable[0x520 / 8])(this); }
};

struct UnkAimTarget_l349b30 {
    u8 pad_0x0[0x10];
    UnkAimPos_l349b30* pos;
    u8 pad_0x18[0x240 - 0x18];
    UnkAimBusy_l349b30* busy;
};

struct UnkAimGun_l349b30 {
    u8 pad_0x0[0x12c];
    u32 field_0x12c;
};

struct UnkAimOwner_l349b30 : UnkAimPos_l349b30 {
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAimGun_l349b30* gun;
};

struct UnkAimState_l349b30 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkAimComponent_l349b30 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l349b30* owner;
    u8 pad_0x38[0x50 - 0x38];
    UnkAimState_l349b30* state;
    u8 pad_0x58[0x2c0 - 0x58];
    f32 band_lo;
    f32 band_hi;
    u8 pad_0x2c8[0x4cc - 0x2c8];
    u32 field_0x4cc;
    u8 pad_0x4d0[0x570 - 0x4d0];
    bool active;
    u8 pad_0x571[0x580 - 0x571];
    u8 aim[8];
    f32 target_angle;
    u8 pad_0x58c[0x680 - 0x58c];
    UnkAimTarget_l349b30* target;
    u8 pad_0x688[0x968 - 0x688];
    bool field_0x968;
};

struct UnkAimArg_l349b30 {
    void** vtable;
    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkAimArg_l349b30*)>(vtable[0])(this);
    }
    bool vf_0x1c0() { return reinterpret_cast<bool (*)(UnkAimArg_l349b30*)>(vtable[0x1c0 / 8])(this); }
};

struct UnkAimDir_l349b30 {
    f32 x;
    f32 y;
    f32 z;
};

void fn_710034a7b4(UnkAimUpdate_b49* self, f32 value);
f32 fn_71003460ec(UnkAimUpdate_b49* self, void* aim, u32 mode, f32 dt);
void TurnAimAngleTowardTargetWithBandSpeed(UnkAimUpdate_b49* self, f32 dt, f32 value);
void fn_710034a170(UnkAimUpdate_b49* self, u32 flag, f32 value);
char* fn_7100927a1c(char* p0);
extern char g_unk_71726b16b8;

void fn_7100349b30(UnkAimComponent_l349b30* self, UnkAimArg_l349b30* arg) {
    auto* aim_update = reinterpret_cast<UnkAimUpdate_b49*>(self);
    self->field_0x968 = true;
    self->field_0x4cc = 0;
    if (self->active) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (self->state) {
            switch (self->state->kind) {
            case 2: {
                f32 angle = fn_71003460ec(aim_update, self->aim, 0x17, -1.0f);
                if (angle < 0.0f)
                    angle += 6.2831855f;
                f32 lo = self->band_lo;
                f32 hi = self->band_hi;
                f32 result = angle;
                if (lo >= 0.0f && hi >= 0.0f) {
                    f32 mid = lo + (hi - lo) * 0.5f;
                    if (angle > lo && angle < mid)
                        result = lo;
                    else if (angle >= mid && angle < hi)
                        result = hi;
                }
                self->target_angle = result;
                TurnAimAngleTowardTargetWithBandSpeed(aim_update, -1.0f, result);
                break;
            }
            case 3:
                fn_710034a170(aim_update, 1, -1.0f);
                break;
            case 1:
                fn_710034a7b4(aim_update, -1.0f);
                break;
            }
        }
        if (self->owner->gun)
            self->owner->gun->field_0x12c = 0;
        if (animation && arg->vf_0x1c0()) {
            u64 hash = reinterpret_cast<const UnkNameId_l349b30*>(fn_7101177ae8(animation, 0xf4061ff25a2163d6))->data->key;
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 2;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero,
                                                  &g_anim_time_ref_from_player_fraction, &mask);
            fn_7101176a88(reinterpret_cast<UnkActorTarget*>(animation), true);
        }
        if (self->state && self->state->kind == 3 && self->target && self->target->pos && self->target->busy &&
            !self->target->busy->vf_0x520()) {
            void* holder = fn_7100defcec(g_unk_7101d47310);
            if (holder) {
                UnkCameraCtrl* ctrl = fn_71010e2080(holder);
                if (ctrl && fn_710009d50c(ctrl->vf_0x0(), fn_7100927674()))
                    fn_7100927a1c(reinterpret_cast<char*>(ctrl));
            }
            if (arg && fn_710009d50c(arg->vf_0x0(), fn_7100832034())) {
                self->field_0x968 = false;
                return;
            }
            if (holder) {
                UnkCameraCtrl* ctrl = fn_71010e2080(holder);
                if (ctrl && reinterpret_cast<bool (*)(UnkCameraCtrl*)>(ctrl->vtable[0x108 / 8])(ctrl)) {
                    UnkAimPos_l349b30* from = self->target->pos;
                    UnkAimOwner_l349b30* owner = self->owner;
                    f32 dx = from->x - owner->x;
                    f32 dy = from->y - owner->y;
                    f32 dz = from->z - owner->z;
                    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
                    UnkAimDir_l349b30 dir;
                    dir.x = dx * inv;
                    dir.y = inv * dy;
                    dir.z = inv * dz;
                    fn_7100e038b0(g_unk_7101d47310, &g_unk_71726b16b8, reinterpret_cast<UnkVec*>(&dir), 0);
                }
            }
        }
    }
    self->field_0x968 = false;
}
