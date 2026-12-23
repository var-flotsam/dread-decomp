// CEmmyLabAIComponent's unit (tools/tu_map.py): the E.M.M.I.'s movement speed. When the lab mode flag is
// clear it is the base component's; otherwise the speed picked from the tunable for the current state
// (patrol, two search states, chase), scaled by a global factor and slowed further when the value at
// +0x29ef8 is below the parameters' limit. Names and layouts are placeholders.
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
#include "types.h"

using base::global::CStrId;

// The two search states' ids, declared as raw storage (as CEmmyAIComponent_IsStateId_b56.cpp does).
// The blackboard property holding the chase mode.
// A global speed factor.
extern f32 g_unk_7101649ddc;

// CEmmyLabAIComponent's tunable values.
struct UnkEmmyLabTunable_l4f7ca4 {
    u8 pad_0x0[0x234];
    f32 patrol_speed;        // 0x234
    f32 search_a_speed;      // 0x238
    f32 search_b_speed;      // 0x23c
    bool scale_by_path;      // 0x240
    f32 chase_speed_max;     // 0x244
    f32 chase_speed_min;     // 0x248
    f32 path_length_far;     // 0x24c
    f32 path_length_near;    // 0x250
    f32 forced_speed;        // 0x254
    f32 search_a_speed_1;    // 0x258
    f32 search_b_speed_1;    // 0x25c
    f32 speed_mode_0;        // 0x260
    f32 forced_speed_mode_0; // 0x264
    f32 chase_far;           // 0x268
    f32 chase_near;          // 0x26c
    f32 chase_mode_1_far;    // 0x270
    f32 chase_mode_1_near;   // 0x274
    f32 forced_far;          // 0x278
    f32 forced_near;         // 0x27c
    f32 slow_factor;         // 0x280
};
static_assert(__builtin_offsetof(UnkEmmyLabTunable_l4f7ca4, slow_factor) == 0x280, "layout");

extern UnkEmmyLabTunable_l4f7ca4 g_tunable_emmy_lab_ai_component;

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

f32 fn_710054bf1c(UnkEmmyLabAI_l4f7ca4* self);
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

static inline f32 Clamp01(f32 t) {
    return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
}

// Maps `value` from the range [in_min, in_max] to [out_min, out_max], held to its ends.
static inline f32 Remap(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max) {
    return out_min + (out_max - out_min) * Clamp01((value - in_min) / (in_max - in_min));
}

static inline bool IsMovementMode4(UnkActor* owner) {
    void* movement = owner->field_0x218;
    return movement && fn_71010cc3a4(movement) == 4;
}

f32 fn_71004f7ca4(UnkEmmyLabAI_l4f7ca4* self) {
    if (!self->lab_mode)
        return fn_710054bf1c(self);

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
        UnkEmmyLabTunable_l4f7ca4& tunable = g_tunable_emmy_lab_ai_component;
        if (self->vf_0x840()) {
            if (flag)
                speed = tunable.forced_speed;
            else if (self->state == 0)
                speed = tunable.forced_speed_mode_0;
            else if (near)
                speed = tunable.forced_near;
            else
                speed = tunable.forced_far;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726ded60)) {
            speed = tunable.patrol_speed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726df038)) {
            s32 mode = self->search_mode;
            if (mode == 0)
                speed = tunable.search_a_speed;
            else
                speed = mode == 1 ? tunable.search_a_speed_1 : speed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726df1a0)) {
            s32 mode = self->search_mode;
            if (mode == 0)
                speed = tunable.search_b_speed;
            else
                speed = mode == 1 ? tunable.search_b_speed_1 : speed;
        } else if (state == *reinterpret_cast<const CStrId*>(g_unk_71726debd0)) {
            if (flag) {
                bool scale = tunable.scale_by_path;
                UnkEmmyLabPath_l4f7ca4* path = nullptr;
                if (scale && (path = FindPath(self))) {
                    speed = Remap(path->length, tunable.path_length_near, tunable.path_length_far,
                                  tunable.chase_speed_min, tunable.chase_speed_max);
                    self->chase_speed = speed;
                } else if (scale && IsMovementMode4(self->owner)) {
                    speed = self->chase_speed;
                } else {
                    speed = tunable.chase_speed_max;
                }
            } else {
                s32 mode = 0;
                if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, g_unk_71726b7cb8))
                    fn_7100395a30(section, g_unk_71726debe0, &mode);
                switch (mode) {
                case 0:
                    if (self->state == 0)
                        speed = tunable.speed_mode_0;
                    else
                        speed = near ? tunable.chase_near : tunable.chase_far;
                    break;
                case 1:
                    if (self->state == 0)
                        speed = tunable.speed_mode_0;
                    else
                        speed = near ? tunable.chase_mode_1_near : tunable.chase_mode_1_far;
                    break;
                }
            }
        }
        speed *= g_unk_7101649ddc;
    }
    if (self->state == 0 && self->field_0x29ef8 < self->param_source->Params()->slow_limit)
        speed *= g_tunable_emmy_lab_ai_component.slow_factor;
    return speed;
}
