// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): aims the dash. Points the
// commander along the owner's facing, clamps the goal to the path's first leg, picks the dash action by
// whether the goal lies ahead, steps back by the run-up and starts the action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkCommanderAI_l45488c;
void CChozoCommanderAIComponent_SetDirectionAndAngleParam(UnkCommanderAI_l45488c* self, const base::math::Vector3* dir);

template <class T>
struct UnkOpt_l44aae8 {
    T value;
    bool has;
};

struct UnkVec3_l44aae8 {
    f32 x, y, z;
};

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkSinkParams_l44aae8 {
    void** vtable;
    UnkOpt_l44aae8<u32> field_0x8;
    UnkOpt_l44aae8<f32> field_0x10;
    UnkOpt_l44aae8<UnkVec3_l44aae8> field_0x18;
    UnkOpt_l44aae8<UnkVec3_l44aae8> field_0x28;
    u32 kind;  // 0x38

    // An empty block: nothing in it is set.
    void Reset() {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        field_0x18 = {};
        field_0x28 = {};
    }
};

struct UnkDashCommander_l44aae8 {
    void** vtable;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkDashCommander_l44aae8*)>(vtable[0])(this);
    }
};

struct UnkHyperDashAim_l44aae8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    u32 field_0x6c;
    u8 pad_0x70[4];
    base::math::Vector3 goal;  // 0x74
    s32 side;                  // 0x80
    u8 pad_0x84[0xbc - 0x84];
    f32 run_up_ahead;   // 0xbc
    f32 run_up_behind;  // 0xc0
};

static inline f32 Sign_l44aae8(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline const base::math::Matrix44& Xform_l44aae8(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

// The translation column, copied word by word as Vector3 copies itself.
static inline base::math::Vector3 Position_l44aae8(UnkActor* actor) {
    base::math::Vector3 v;
    reinterpret_cast<a_u32&>(v.x) = reinterpret_cast<const a_u32&>(actor->field_0x44);
    reinterpret_cast<a_u32&>(v.y) = reinterpret_cast<const a_u32&>(actor->field_0x54);
    reinterpret_cast<a_u32&>(v.z) = reinterpret_cast<const a_u32&>(actor->field_0x64);
    return v;
}

static inline base::math::Vector3 Facing_l44aae8(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

bool fn_710044aae8(UnkHyperDashAim_l44aae8* self) {
    auto* ai = static_cast<UnkDashCommander_l44aae8*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710044e708()))
        return false;

    self->field_0x6c = 0;
    {
        base::math::Vector3 facing;
        facing = Facing_l44aae8(Xform_l44aae8(self->owner));
        CChozoCommanderAIComponent_SetDirectionAndAngleParam(reinterpret_cast<UnkCommanderAI_l45488c*>(ai), &facing);
    }

    const base::math::Vector3 pos = Position_l44aae8(self->owner);
    f32 start = pos.x;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &start);
    f32 end = pos.x;
    fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end);
    self->goal.x = self->goal.x <= start ? start : (self->goal.x >= end ? end : self->goal.x);
    const base::math::Vector3 to_goal(self->goal.x - pos.x, self->goal.y - pos.y, self->goal.z - pos.z);
    const base::math::Vector3 ahead = Facing_l44aae8(Xform_l44aae8(self->owner));
    f32 run_up;
    u64 action;
    if (to_goal.x * ahead.x + to_goal.y * ahead.y + to_goal.z * ahead.z > 0.0f) {
        run_up = self->run_up_ahead;
        action = 0xeea5914369e3f8c5;
        self->side = (s32)Sign_l44aae8(Xform_l44aae8(self->owner).m[2]);
    } else {
        run_up = self->run_up_behind;
        action = 0xd39403c349e3ebb1;
        self->side = (s32)Sign_l44aae8(-Xform_l44aae8(self->owner).m[2]);
    }
    self->goal.x -= run_up * Sign_l44aae8(Xform_l44aae8(self->owner).m[2]);

    UnkActor* owner = self->owner;
    UnkSinkParams_l44aae8 params;
    if (UnkEffectSink* sink = static_cast<UnkEffectSink*>(owner->field_0x218)) {
        f32 offset = self->goal.x - owner->field_0x44;
        if (Sign_l44aae8(offset) != (f32)self->side)
            offset = 0.0f;
        params.Reset();
        params.field_0x10.value = __builtin_fabsf(offset);
        params.field_0x10.has = true;
        fn_71010c7e6c(sink, &params, 0);
    }

    void* animation = self->owner->field_0x220;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode,
                                                 &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}
