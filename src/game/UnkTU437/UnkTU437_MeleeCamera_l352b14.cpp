// Unit 437 (CAimComponent): takes the melee target from `owner` and, when asked, points the melee camera
// at it: in the melee's second state through the camera effects (the preset the owner's override
// track names), otherwise by setting up and starting the CMeleeCameraCtrl.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCameraComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkVec.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassOverrideMeleeCameraFXPresetTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkCameraOwner_l3530d4;
void fn_71003530d4(UnkCameraOwner_l3530d4* self);
struct UnkSyncBlockCameraTarget;
void CSynchronizedBlockCameraCtrl_SetTarget(UnkSyncBlockCameraTarget* self, UnkWeakTarget* target);

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726b16c0;  // the default preset
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726b16c8;

struct UnkMeleeConfig_l352b14 {
    u8 pad_0x0[0x144];
    u32 field_0x144;
    u32 field_0x148;
    u8 pad_0x14c[0x2e1];
    u8 field_0x42d;
};
static_assert(__builtin_offsetof(UnkMeleeConfig_l352b14, field_0x42d) == 0x42d, "layout");

struct UnkMelee_l352b14 {
    virtual s32 vf_0x0();
    using StateFn = s32 (*)(UnkMelee_l352b14*);
    using BusyFn = bool (*)(UnkMelee_l352b14*);
    s32 State() { return (*reinterpret_cast<StateFn**>(this))[0x520 / 8](this); }
    bool IsBusy() { return (*reinterpret_cast<BusyFn**>(this))[0x630 / 8](this); }
    u8 pad_0x8[0x1608];
    UnkMeleeConfig_l352b14* config;  // 0x1610
};
static_assert(__builtin_offsetof(UnkMelee_l352b14, config) == 0x1610, "layout");

struct UnkMeleeTargetEntity_l352b14 {
    u8 pad_0x0[0x240];
    UnkMelee_l352b14* melee;  // 0x240
};

struct UnkMeleeSource_l352b14 {
    u8 pad_0x0[0x1b8];
    void* field_0x1b8;
};

struct UnkMeleeCamera_l352b14 {
    u8 pad_0x0[0x2c0];
    CStrId preset;  // 0x2c0
    f32 dir_x;      // 0x2c8
    f32 dir_y;
    f32 dir_z;
    f32 field_0x2d4;
    f32 field_0x2d8;
    u8 pad_0x2dc[0x4];
    CStrId effect;  // 0x2e0
    u8 pad_0x2e8[0x4];
    f32 field_0x2ec;
    f32 field_0x2f0;
    f32 field_0x2f4;
    f32 field_0x2f8;
    f32 field_0x2fc;
    f32 field_0x300;
    u32 field_0x304;
    u32 field_0x308;
    u8 pad_0x30c[0x24];
    u8 field_0x330;
};
static_assert(__builtin_offsetof(UnkMeleeCamera_l352b14, field_0x330) == 0x330, "layout");

struct UnkMeleePresetTrack_l352b14 {
    u8 pad_0x0[0x18];
    CStrId preset;  // 0x18
};

struct UnkMeleeAim_l352b14 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x648];
    WeakHandle* target;  // 0x680
};
static_assert(__builtin_offsetof(UnkMeleeAim_l352b14, target) == 0x680, "layout");

struct UnkVec_l352b14 {
    f32 x, y, z;
};

static inline UnkVec_l352b14 operator-(const UnkVec_l352b14& a, const UnkVec_l352b14& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// Scales the vector to unit length in place.
static inline void Normalize(UnkVec_l352b14& v) {
    f32 inv = 1.0f / (__builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

static inline UnkVec_l352b14 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_7100352b14(void* body_field, UnkActor* owner, bool flag) {
    UnkMeleeAim_l352b14* self = static_cast<UnkMeleeAim_l352b14*>(body_field);
    ResetRef(&self->target);
    if (!owner || !reinterpret_cast<UnkMeleeSource_l352b14*>(owner)->field_0x1b8)
        return;
    AssignRef(&self->target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(owner)));
    WeakHandle* handle = self->target;
    if (!handle || !handle->target)
        return;
    UnkMelee_l352b14* melee = reinterpret_cast<UnkMeleeTargetEntity_l352b14*>(handle->target)->melee;
    if (!melee)
        return;
    if (!flag)
        return;
    UnkMeleeConfig_l352b14* config = melee->config;
    if (!config)
        return;

    if (melee->State() != 0) {
        if (melee->State() != 2)
            return;
        UnkVec_l352b14 dir = Pos(reinterpret_cast<UnkActor*>(self->target->target)) - Pos(self->owner);
        Normalize(dir);
        UnkTrackQuery query = {CCharClassOverrideMeleeCameraFXPresetTrack::refl_GetClass(), nullptr, -1.0f};
        UnkMeleePresetTrack_l352b14* track = nullptr;
        if (void* animation = self->owner->field_0x220) {
            fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &query);
            track = reinterpret_cast<UnkMeleePresetTrack_l352b14*>(query.result);
        }
        if (track)
            fn_7100e038b0(g_unk_7101d47310, &track->preset, reinterpret_cast<UnkVec*>(&dir), 0);
        else
            fn_7100e038b0(g_unk_7101d47310, &g_unk_71726b16c0, reinterpret_cast<UnkVec*>(&dir), 0);
        UnkGameManager* manager = g_unk_7101d47310;
        base::global::CRntString name(g_unk_71726b16c8.Text());
        fn_7100df6d3c(manager, &name, 0.01f, 0.33f);
        return;
    }

    if (melee->IsBusy())
        return;
    void* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder)
        return;
    UnkCameraCtrl* current = fn_71010e2080(holder);
    if (current && fn_710009d50c(current->vf_0x0(), fn_7100927674()))
        fn_71003530d4(static_cast<UnkCameraOwner_l3530d4*>(holder));
    UnkCameraCtrl* found = fn_71010e389c(holder, &GameManagerIdTable().field_0x1780);
    if (!found || found->vf_0x0() != fn_7100927674())
        return;
    auto* camera = reinterpret_cast<UnkMeleeCamera_l352b14*>(found);
    CSynchronizedBlockCameraCtrl_SetTarget(reinterpret_cast<UnkSyncBlockCameraTarget*>(camera),
                  self->target ? reinterpret_cast<UnkWeakTarget*>(self->target->target) : nullptr);
    camera->field_0x304 = config->field_0x148;
    camera->field_0x330 = config->field_0x42d;
    camera->field_0x2ec = 100.0f;
    camera->field_0x2f0 = 50.0f;
    camera->field_0x2f4 = 0.0f;
    camera->field_0x2f8 = 100.0f;
    camera->field_0x2fc = 50.0f;
    camera->field_0x300 = 0.0f;
    camera->field_0x308 = config->field_0x144;
    UnkVec_l352b14 dir = Pos(reinterpret_cast<UnkActor*>(self->target->target)) - Pos(self->owner);
    Normalize(dir);
    UnkTrackQuery query = {CCharClassOverrideMeleeCameraFXPresetTrack::refl_GetClass(), nullptr, -1.0f};
    UnkMeleePresetTrack_l352b14* track = nullptr;
    if (void* animation = self->owner->field_0x220) {
        fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &query);
        track = reinterpret_cast<UnkMeleePresetTrack_l352b14*>(query.result);
    }
    if (track)
        camera->preset = track->preset;
    else
        camera->preset = g_unk_71726b16c0;
    camera->dir_x = dir.x;
    camera->dir_y = dir.y;
    camera->dir_z = dir.z;
    camera->field_0x2d4 = 0.33f;
    camera->field_0x2d8 = 0.01f;
    camera->effect = g_unk_71726b16c8;
    fn_71010e4168(holder, &GameManagerIdTable().field_0x1780, false);
}
