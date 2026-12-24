// CChozoCommanderAIComponent's unit (tools/tu_map.py): the commander's melee step. While its melee action plays, it
// works out how fast the action must run to reach the target, sends the target its melee action and, on a fall,
// turns the melee camera on the two; a Ki counter that the target answers turns the camera too.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU1730.h"
#include "game/UnkTimeline.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::CClass;

struct UnkCls_710117af10;
struct UnkStruct_710117af10;
struct UnkStruct_7101176ea8;
struct UnkSyncBlockCameraTarget;
struct UnkWeakTarget;
struct UnkCameraOwner_l3530d4;

void fn_710110ca70(void* self);
void CSynchronizedBlockCameraCtrl_SetTarget(UnkSyncBlockCameraTarget* self, UnkWeakTarget* target);
void fn_71003530d4(UnkCameraOwner_l3530d4* self);

// The name of the commander's melee action.
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c9508;

// The attack the commander is on, a reflected object.
struct UnkCommanderAttack_l45332c {
    void** vtable;

    const CClass* vf_0x0() {
        return reinterpret_cast<const CClass* (*)(UnkCommanderAttack_l45332c*)>(vtable[0])(this);
    }
};

struct UnkMeleeState_l45332c {
    u8 pad_0x0[0xf9];
    bool falling;  // 0xf9
};

struct UnkMeleeParams_l45332c {
    u8 pad_0x0[0x144];
    f32 field_0x144;
    f32 field_0x148;
    u8 pad_0x14c[0x42d - 0x14c];
    bool field_0x42d;
};

// A CMeleeCameraCtrl: its FX preset, the direction it looks along and its tuning.
struct UnkMeleeCameraCtrl_l45332c {
    void** vtable;
    u8 pad_0x8[0x2c0 - 0x8];
    CStrId preset;  // 0x2c0
    CVector3D dir;  // 0x2c8
    f32 field_0x2d4;
    f32 field_0x2d8;
    u8 pad_0x2dc[0x2e0 - 0x2dc];
    CStrId effect;  // 0x2e0
    u8 pad_0x2e8[0x2ec - 0x2e8];
    f32 field_0x2ec;
    f32 field_0x2f0;
    f32 field_0x2f4;
    f32 field_0x2f8;
    f32 field_0x2fc;
    f32 field_0x300;
    f32 field_0x304;
    f32 field_0x308;
    u8 pad_0x30c[0x330 - 0x30c];
    bool field_0x330;

    void SetPreset(const CStrId& id, const CVector3D& direction) {
        preset = id;
        dir = direction;
    }
    void SetEffect(const CStrId& id, f32 a, f32 b) {
        field_0x2d4 = a;
        field_0x2d8 = b;
        effect = id;
    }
    void SetBox() {
        field_0x2ec = 100.0f;
        field_0x2f0 = 50.0f;
        field_0x2f4 = 0.0f;
        field_0x2f8 = 100.0f;
        field_0x2fc = 50.0f;
        field_0x300 = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkMeleeCameraCtrl_l45332c, field_0x330) == 0x330, "melee camera layout");

struct UnkCommanderAI_l45332c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1148 - 0x38];
    UnkCommanderAttack_l45332c* attack;  // 0x1148
    u8 pad_0x1150[0x149a0 - 0x1150];
    UnkMeleeParams_l45332c* params;  // 0x149a0
    u8 pad_0x149a8[0x15d07 - 0x149a8];
    bool countered;  // 0x15d07
    u8 pad_0x15d08[0x15ee4 - 0x15d08];
    f32 approach_time;  // 0x15ee4
};
static_assert(__builtin_offsetof(UnkCommanderAI_l45332c, approach_time) == 0x15ee4, "commander layout");

static inline CVector3D Position(const UnkActor* actor) {
    CVector3D p;
    p.x = actor->field_0x44;
    p.y = actor->field_0x54;
    p.z = actor->field_0x64;
    return p;
}

// The direction from `from` to `to`, normalised.
static inline CVector3D Direction(const CVector3D& to, const CVector3D& from) {
    CVector3D v;
    v.x = to.x - from.x;
    v.y = to.y - from.y;
    v.z = to.z - from.z;
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
    return v;
}

static inline const base::math::Matrix44& TransformOf(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline f32 Sign(f32 value) {
    return (f32)((value > 0.0f) - (value < 0.0f));
}

// The length of the motion the timeline makes from its start to its end.
static inline f32 MotionLength(UnkTimeline* timeline) {
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    return __builtin_fabsf(motion.xform.m[2][3]);
}

// Whether the camera is a CMeleeCameraCtrl itself, not of a class derived from it.
static inline bool IsMeleeCamera(UnkCameraCtrl* camera) {
    return camera->vf_0x0() == fn_7100927674();
}

void fn_710045332c(UnkCommanderAI_l45332c* self) {
    static const u64 kFullBodyTrack = 0xf4061ff25a2163d6;

    fn_710110ca70(self);
    void* own_animation = self->owner->field_0x220;
    if (own_animation && CAnimationComponent_IsPlayingActionNameContaining(
                             static_cast<UnkStruct_710117af10*>(own_animation),
                             reinterpret_cast<UnkCls_710117af10**>(&g_unk_71726c9508), false)) {
        auto* timeline = static_cast<UnkTimeline*>(
            fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220),
                          reinterpret_cast<void*>(g_unk_71726c9508.data->Key())));
        if (timeline) {
            f32 length = MotionLength(timeline);
            f32 facing = Sign(TransformOf(self->owner).m[2]);
            f32 distance = (self->owner->field_0x44 - fn_7100d7c990(self->owner)->field_0x44) * facing + 600.0f;
            self->approach_time = distance / length;
        }

        UnkActor* target = fn_7100d7c990(self->owner);
        void* animation = nullptr;
        UnkMeleeState_l45332c* state = nullptr;
        if (target) {
            animation = target->field_0x220;
            state = static_cast<UnkMeleeState_l45332c*>(target->field_0x1f0);
        }
        if (animation && state) {
            if (!state->falling) {
                UnkSendAction(animation, StringCrc64("meleesuccess_commander", 22), kFullBodyTrack, 1,
                              base::global::timeline::AllLayers().bits);
            } else {
                UnkSendAction(animation, StringCrc64("meleefallsuccess", 16), kFullBodyTrack, 1,
                              g_action_blend_time_default, AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, 4.0f},
                              base::global::timeline::AllLayers().bits);
                if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
                    UnkCameraCtrl* current = fn_71010e2080(holder);
                    if (current && fn_710009d50c(current->vf_0x0(), fn_7100927674()))
                        fn_71003530d4(static_cast<UnkCameraOwner_l3530d4*>(holder));
                    UnkCameraCtrl* found = fn_71010e389c(holder, &GameManagerIdTable().field_0x1780);
                    if (found && IsMeleeCamera(found)) {
                        auto* camera = reinterpret_cast<UnkMeleeCameraCtrl_l45332c*>(found);
                        CSynchronizedBlockCameraCtrl_SetTarget(reinterpret_cast<UnkSyncBlockCameraTarget*>(camera),
                                                               reinterpret_cast<UnkWeakTarget*>(self->owner));
                        camera->field_0x304 = self->params->field_0x148;
                        camera->field_0x330 = self->params->field_0x42d;
                        camera->SetBox();
                        camera->field_0x308 = self->params->field_0x144;
                        CVector3D dir = Direction(Position(self->owner), Position(target));
                        camera->SetPreset(CStrId("MELEE", true), dir);
                        camera->SetEffect(CStrId("diss", true), 0.33f, 0.01f);
                        fn_71010e4168(holder, &GameManagerIdTable().field_0x1780, false);
                    }
                }
            }
        }
    }

    if (!self->attack || !fn_710009d50c(self->attack->vf_0x0(), fn_710042e3d4()))
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !target->field_0x2f8 || !fn_710092b6f8(target->field_0x2f8))
        return;
    self->countered = true;
    static CStrId s_counter("MELEE_COUNTER", true);
    static CStrId s_effect("qz2si", true);
    void* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder)
        return;
    UnkCameraCtrl* current = fn_71010e2080(holder);
    if (current && fn_710009d50c(current->vf_0x0(), fn_7100927674()))
        return;
    UnkCameraCtrl* found = fn_71010e389c(holder, &GameManagerIdTable().field_0x1780);
    if (!found || !IsMeleeCamera(found))
        return;
    auto* camera = reinterpret_cast<UnkMeleeCameraCtrl_l45332c*>(found);
    CSynchronizedBlockCameraCtrl_SetTarget(reinterpret_cast<UnkSyncBlockCameraTarget*>(camera),
                                           reinterpret_cast<UnkWeakTarget*>(self->owner));
    camera->field_0x304 = 0.5f;
    camera->field_0x308 = 1200.0f;
    camera->SetBox();
    TransformOf(self->owner);
    camera->SetEffect(s_effect, 0.6f, 0.08f);
    fn_71010e4168(holder, &GameManagerIdTable().field_0x1780, false);
}
