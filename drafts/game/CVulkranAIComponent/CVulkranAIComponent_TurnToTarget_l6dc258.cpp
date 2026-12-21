// CVulkranAIComponent unit: when its timer runs out, picks one of two actions by whether the actor it acts
// against is behind the owner, plays it, and turns the owner's steering the opposite way. Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkVulkranVec_l6dc258 {
    f32 x, y, z;
};

struct UnkVulkranQuery_l6dc258 {
    void** vtable;
    UnkVulkranVec_l6dc258 dir;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const UnkVulkranVec_l6dc258& d) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        dir = d;
        field_0x14 = 1;
    }
};

struct UnkVulkranActionName_l6dc258 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkVulkranTimer_l6dc258 {
    void* field_0x0;
    u8 enabled;
    u8 pad_0x9[3];
    f32 time;
};

struct UnkVulkranAI_l6dc258 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[5];
    u8 done;  // 0x3d
    u8 pad_0x3e[0x146c8 - 0x3e];
    UnkVulkranTimer_l6dc258 timer;  // 0x146c8
};

UnkVulkranActionName_l6dc258** fn_71006dabc0(void* a);
UnkVulkranActionName_l6dc258** fn_71006dabcc(void* a);

void fn_71006dc258(UnkVulkranAI_l6dc258* self, f32 dt) {
    if (!self->timer.enabled)
        return;
    UnkVulkranTimer_l6dc258* timer = &self->timer;
    if (!(timer->time > 0.001f))
        return;
    if (self->owner->field_0x2c8 && fn_71007f9f20(self->owner->field_0x2c8))
        return;
    timer->time -= dt;
    if (!(timer->time < 0.001f))
        return;

    bool behind = false;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkVulkranActionName_l6dc258** name;
    if (target) {
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        f32 fx = m.m[2];
        f32 fy = m.m[6];
        f32 fz = m.m[10];
        UnkActor* t = fn_7100d7c990(self->owner);
        UnkVulkranVec_l6dc258 tp = {t->field_0x44, t->field_0x54, t->field_0x64};
        UnkVulkranVec_l6dc258 op = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
        f32 dot = fx * (tp.x - op.x) + fy * (tp.y - op.y) + fz * (tp.z - op.z);
        behind = dot < -0.001f;
    }
    if (behind)
        name = fn_71006dabcc(timer->field_0x0);
    else
        name = fn_71006dabc0(timer->field_0x0);

    void* anim = self->owner->field_0x220;
    if (anim) {
        base::reflection::UnkReflTypeIdArg mode;
        base::reflection::UnkReflTypeIdArg mask;
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(anim, (*name)->hash, 0xf4061ff25a2163d6, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    }

    if (behind) {
        void* steering = self->owner->field_0x298;
        if (steering) {
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
            UnkVulkranVec_l6dc258 dir = {-m.m[2], -m.m[6], -m.m[10]};
            UnkVulkranQuery_l6dc258 query;
            query.Set(dir);
            fn_71006f4b0c(steering, &query, 0);
        }
    }
    self->done = 1;
}
