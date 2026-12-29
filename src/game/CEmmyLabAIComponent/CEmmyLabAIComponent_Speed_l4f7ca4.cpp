// CEmmyLabAIComponent's unit (tools/tu_map.py): the E.M.M.I.'s movement speed. When the lab mode flag is
// clear it is the base component's; otherwise the speed picked from the tunable for the current state
// (patrol, two search states, chase), scaled by a global factor and slowed further when the value at
// +0x29ef8 is below the parameters' limit. Names and layouts are placeholders, the tunable's are its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyPatrolSearchingAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "reflected/CCharClassEmmyLabAIComponent/CTunableEmmyLabAIComponent.h"
#include "types.h"

using base::global::CStrId;

extern CCharClassEmmyLabAIComponent::CTunableEmmyLabAIComponent g_tunable_emmy_lab_ai_component;

// A global speed factor.
extern f32 g_unk_7101649ddc;

struct UnkEmmyLabParams_l4f7ca4 {
    u8 pad_0x0[0x9c];
    f32 near_distance;  // 0x9c
    u8 pad_0xa0[0x4];
    f32 slow_limit;  // 0xa4
};

struct UnkEmmyLabParamSource_l4f7ca4 {
    void** vtable;

    UnkEmmyLabParams_l4f7ca4* Params() {
        return reinterpret_cast<UnkEmmyLabParams_l4f7ca4* (*)(UnkEmmyLabParamSource_l4f7ca4*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyLabPath_l4f7ca4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x12a80 - 0x8];
    f32 length;  // 0x12a80
};

struct UnkEmmyLabAI_l4f7ca4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14c08 - 0x1350];
    f32 speed;  // 0x14c08
    u8 pad_0x14c0c[0xc];
    f32 chase_speed;  // 0x14c18
    u8 pad_0x14c1c[0x27720 - 0x14c1c];
    bool field_0x27720;
    u8 pad_0x27721[0x29eec - 0x27721];
    s32 search_mode;  // 0x29eec
    s32 state;        // 0x29ef0
    u8 pad_0x29ef4[0x4];
    f32 field_0x29ef8;
    u8 pad_0x29efc[0x2a6f8 - 0x29efc];
    UnkEmmyLabParamSource_l4f7ca4* param_source;  // 0x2a6f8
    u8 pad_0x2a700[0x2a714 - 0x2a700];
    bool lab_mode;  // 0x2a714

    bool vf_0x7f0() { return reinterpret_cast<bool (*)(UnkEmmyLabAI_l4f7ca4*)>(vtable[0x7f0 / 8])(this); }
    bool vf_0x840() { return reinterpret_cast<bool (*)(UnkEmmyLabAI_l4f7ca4*)>(vtable[0x840 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7ca4, chase_speed) == 0x14c18, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7ca4, state) == 0x29ef0, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7ca4, param_source) == 0x2a6f8, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7ca4, lab_mode) == 0x2a714, "layout");

// A string id built empty: the constructor inlined with no string.
struct UnkEmptyStrId_l4f7ca4 : CStrId {
    UnkEmptyStrId_l4f7ca4() : CStrId(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
};

struct UnkEmmyAI_b57a3;
struct UnkNavComponent_b66a4;
struct UnkNavPath_b66a4;

struct UnkEmmyAI_l54bf1c;
f32 fn_710054bf1c(UnkEmmyAI_l54bf1c* self);
bool fn_7100545bc0(UnkEmmyLabAI_l4f7ca4* self, CStrId* state);
bool fn_710054c504(UnkEmmyAI_b57a3* self, bool flag);
UnkNavPath_b66a4* fn_71006f4e78(UnkNavComponent_b66a4* self);

// The owner's navigation path, when it is a navmesh path.
static inline UnkEmmyLabPath_l4f7ca4* FindPath(UnkEmmyLabAI_l4f7ca4* self) {
    fn_7100d7c990(self->owner);
    UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(self));
    if (!navigation)
        return nullptr;
    UnkEmmyLabPath_l4f7ca4* path =
        reinterpret_cast<UnkEmmyLabPath_l4f7ca4*>(fn_71006f4e78(reinterpret_cast<UnkNavComponent_b66a4*>(navigation)));
    if (!path || !fn_710009d50c(path->refl_GetDynamicClass(), fn_71002acd74()))
        return nullptr;
    return path;
}

static inline f32 Clamp01(f32 t) { return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f; }

// Maps `value` from the range [in_min, in_max] to [out_min, out_max], held to
// its ends.
static inline f32 Remap(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max) {
    f32 in_range = in_max - in_min;
    return out_min + (out_max - out_min) * Clamp01((value - in_min) / in_range);
}

static inline bool IsMovementMode4(UnkActor* owner) {
    void* movement = owner->field_0x218;
    return movement && fn_71010cc3a4(movement) == 4;
}

f32 fn_71004f7ca4(UnkEmmyLabAI_l4f7ca4* self) {
    if (!self->lab_mode)
        return fn_710054bf1c(reinterpret_cast<UnkEmmyAI_l54bf1c*>(self));

    f32 speed = self->speed;
    UnkEmptyStrId_l4f7ca4 state;
    if (fn_7100545bc0(self, &state)) {
        bool flag = self->field_0x27720;
        bool near = false;
        if (self->state == 1) {
            if (!self->vf_0x7f0() || fn_710054c504(reinterpret_cast<UnkEmmyAI_b57a3*>(self), false))
                near = __builtin_fabsf(self->owner->field_0x44 - fn_7100d7c990(self->owner)->field_0x44) <
                       self->param_source->Params()->near_distance;
        }
        const CCharClassEmmyLabAIComponent::CTunableEmmyLabAIComponent& tunable = g_tunable_emmy_lab_ai_component;
        if (self->vf_0x840()) {
            if (flag)
                speed = tunable.fSpeedBoosterPhase1OutOfCameraSpeed;
            else if (self->state == 0)
                speed = tunable.fSpeedBoosterPhase2ProtectorOnOutOfCameraSpeed;
            else if (near)
                speed = tunable.fSpeedBoosterPhase2ProtectorDestroyedOutOfCameraCloseSpeed;
            else
                speed = tunable.fSpeedBoosterPhase2ProtectorDestroyedOutOfCameraFarSpeed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726ded60)) {
            speed = tunable.fSpeedBoosterPhase1PatrolSpeed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726df038)) {
            s32 mode = self->search_mode;
            if (mode == 0)
                speed = tunable.fSpeedBoosterPhase1PatrolSearchSpeed;
            else
                speed = mode == 1 ? tunable.fSpeedBoosterPhase1PatrolSearch2Speed : speed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726df1a0)) {
            s32 mode = self->search_mode;
            if (mode == 0)
                speed = tunable.fSpeedBoosterPhase1SearchSpeed;
            else
                speed = mode == 1 ? tunable.fSpeedBoosterPhase1Search2Speed : speed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726debd0)) {
            if (flag) {
                bool scale = tunable.bSpeedBoosterPhase1ChaseSpeedModulation;
                UnkEmmyLabPath_l4f7ca4* path = nullptr;
                if (scale && (path = FindPath(self))) {
                    speed = Remap(path->length, tunable.fSpeedBoosterPhase1CloseDistChaseSpeed,
                                  tunable.fSpeedBoosterPhase1FarDistChaseSpeed,
                                  tunable.fSpeedBoosterPhase1CloseChaseSpeed, tunable.fSpeedBoosterPhase1ChaseSpeed);
                    self->chase_speed = speed;
                } else if (scale && IsMovementMode4(self->owner)) {
                    speed = self->chase_speed;
                } else {
                    speed = tunable.fSpeedBoosterPhase1ChaseSpeed;
                }
            } else {
                s32 mode = 0;
                if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, g_unk_71726b7cb8))
                    fn_7100395a30(section, g_unk_71726debe0, &mode);
                switch (mode) {
                case 0:
                    if (self->state == 0)
                        speed = tunable.fSpeedBoosterPhase2ProtectorOnChaseSpeed;
                    else
                        speed = near ? tunable.fSpeedBoosterPhase2ProtectorDestroyedChaseCloseSpeed
                                     : tunable.fSpeedBoosterPhase2ProtectorDestroyedChaseFarSpeed;
                    break;
                case 1:
                    if (self->state == 0)
                        speed = tunable.fSpeedBoosterPhase2ProtectorOnChaseSpeed;
                    else
                        speed = near ? tunable.fSpeedBoosterPhase2ProtectorDestroyedChase2FeetCloseSpeed
                                     : tunable.fSpeedBoosterPhase2ProtectorDestroyedChase2FeetFarSpeed;
                    break;
                }
            }
        }
        speed *= g_unk_7101649ddc;
    }
    if (self->state == 0 && self->field_0x29ef8 < self->param_source->Params()->slow_limit)
        speed *= g_tunable_emmy_lab_ai_component.fSpeedBoosterPhase2ProtectionHeadImpactedSpeedFactor;
    return speed;
}
