// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): aims the dash. Points the
// commander along the owner's facing, clamps the dash x to the path's first leg, picks the dash action by
// whether the goal lies ahead, steps back by the run-up and sends the action. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

using base::math::CVector3D;

struct UnkCommanderAI_l45488c;
void CChozoCommanderAIComponent_SetDirectionAndAngleParam(UnkCommanderAI_l45488c* self, const base::math::Vector3* dir);

template <class T>
struct UnkOpt_b49 {
    T value;
    bool has;
};

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkSinkParams_b49 {
    void** vtable;
    UnkOpt_b49<u32> field_0x8;
    UnkOpt_b49<f32> field_0x10;
    UnkOpt_b49<CVector3D> field_0x18;
    UnkOpt_b49<CVector3D> field_0x28;
    u32 kind;  // 0x38
};

struct UnkEffectSink;

struct UnkDashAimAI_l44aae8 {
    void** vtable;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkDashAimAI_l44aae8*)>(vtable[0])(this);
    }
};

struct UnkHyperDashAim_l44aae8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    u32 field_0x6c;
    u8 pad_0x70[4];
    f32 goal_x;  // 0x74
    f32 goal_y;  // 0x78
    f32 goal_z;  // 0x7c
    s32 side;    // 0x80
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

static inline CVector3D Pos_l44aae8(UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

bool fn_710044aae8(UnkHyperDashAim_l44aae8* self) {
    auto* ai = static_cast<UnkDashAimAI_l44aae8*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710044e708()))
        return false;

    self->field_0x6c = 0;
    {
        const base::math::Matrix44& m = Xform_l44aae8(self->owner);
        base::math::Vector3 facing(m.m[2], m.m[6], m.m[10]);
        CChozoCommanderAIComponent_SetDirectionAndAngleParam(reinterpret_cast<UnkCommanderAI_l45488c*>(ai), &facing);
    }

    CVector3D pos = Pos_l44aae8(self->owner);
    f32 start = pos.x;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &start);
    f32 end = pos.x;
    fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end);
    f32 goal = self->goal_x;
    goal = goal <= start ? start : (goal >= end ? end : goal);
    self->goal_x = goal;
    f32 dx = goal - pos.x;
    f32 dy = self->goal_y - pos.y;
    f32 dz = self->goal_z - pos.z;

    const base::math::Matrix44& n = Xform_l44aae8(self->owner);
    f32 run_up;
    u64 action;
    if (dx * n.m[2] + dy * n.m[6] + dz * n.m[10] > 0.0f) {
        run_up = self->run_up_ahead;
        f32 f = Xform_l44aae8(self->owner).m[2];
        action = 0xeea5914369e3f8c5;
        self->side = (s32)(f32)((f > 0.0f) - (f < 0.0f));
    } else {
        run_up = self->run_up_behind;
        f32 f = Xform_l44aae8(self->owner).m[2];
        action = 0xd39403c349e3ebb1;
        self->side = (s32)(f32)((f < 0.0f) - (f > 0.0f));
    }
    self->goal_x = self->goal_x - run_up * Sign_l44aae8(Xform_l44aae8(self->owner).m[2]);

    UnkActor* owner = self->owner;
    if (UnkEffectSink* sink = static_cast<UnkEffectSink*>(owner->field_0x218)) {
        f32 offset = self->goal_x - owner->field_0x44;
        UnkSinkParams_b49 params;
        params.field_0x8.has = false;
        params.kind = 0;
        __builtin_memset(&params.field_0x28, 0, 13);
        __builtin_memset(&params.field_0x18, 0, 13);
        params.vtable = g_unk_7101a24b80 + 2;
        params.field_0x10.has = true;
        params.field_0x10.value = __builtin_fabsf(Sign_l44aae8(offset) != (f32)self->side ? 0.0f : offset);
        fn_71010c7e6c(sink, &params, 0);
    }

    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(self->owner->field_0x220, action, 0xf4061ff25a2163d6, &mode,
                                                 &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}
