// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): the dash's update. State 2 waits for
// the owner to rise to the band, then aims the commander at a point beside the target; state 3 steers toward
// that point and, once the owner is low enough, faces the target, checks the attack's reach and aims the dash.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"
#include <math.h>

using base::math::Vector3;

struct UnkHyperDashAttackAction_l449e48;
struct UnkCommanderAI_l45488c;
void CChozoCommanderAIComponent_SetDirectionAndAngleParam(UnkCommanderAI_l45488c* self, const base::math::Vector3* dir);
struct UnkHyperDashAim_l44aae8;
bool fn_710044aae8(UnkHyperDashAim_l44aae8* self);

// The commander's dash state: whether the dash may hit, and how far its goal is.
struct UnkDashState_l44a010 {
    bool can_hit;  // 0x0
    u8 pad_0x1[0xf];
    f32 distance;  // 0x10
};

struct UnkDashCommander_l44a010 {
    void** vtable;
    u8 pad_0x8[0x15ed0 - 0x8];
    UnkDashState_l44a010 dash;  // 0x15ed0

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkDashCommander_l44a010*)>(vtable[0])(this);
    }
};

// The direction request sent to the owner's navigation (vtable g_unk_7101a24b58).
struct UnkDashQuery_l44a010 {
    void** vtable;
    Vector3 dir;   // 0x8
    bool has_dir;  // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    explicit UnkDashQuery_l44a010(const Vector3& d) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = false;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        dir = d;
        has_dir = true;
    }
};

struct UnkDashAttack_l44a010 {
    void** vtable;

    bool vf_0xe8(const Vector3& goal) {
        return reinterpret_cast<bool (*)(UnkDashAttack_l44a010*, const Vector3*)>(vtable[0xe8 / 8])(this, &goal);
    }
};

struct UnkHyperDashUpdate_l44a010 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    s32 state;  // 0x6c
    bool field_0x70;
    u8 pad_0x71[3];
    Vector3 goal;  // 0x74
    s32 side;      // 0x80
    u8 pad_0x84[0xa8 - 0x84];
    f32 low;      // 0xa8
    f32 high;     // 0xac
    Vector3 aim;  // 0xb0
};
static_assert(__builtin_offsetof(UnkHyperDashUpdate_l44a010, aim) == 0xb0, "layout");

static inline f32 Sign_l44a010(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline f32 FacingSign_l44a010(UnkActor* actor) {
    return Sign_l44a010(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)).m[2]);
}

// The translation column, copied word by word as Vector3 copies itself.
static inline Vector3 Position_l44a010(UnkActor* actor) {
    Vector3 v;
    reinterpret_cast<a_u32&>(v.x) = reinterpret_cast<const a_u32&>(actor->field_0x44);
    reinterpret_cast<a_u32&>(v.y) = reinterpret_cast<const a_u32&>(actor->field_0x54);
    reinterpret_cast<a_u32&>(v.z) = reinterpret_cast<const a_u32&>(actor->field_0x64);
    return v;
}

void fn_710044a010(UnkHyperDashAttackAction_l449e48* action) {
    auto* self = reinterpret_cast<UnkHyperDashUpdate_l44a010*>(action);
    auto* component = static_cast<UnkDashCommander_l44a010*>(self->owner->field_0x240);
    UnkDashCommander_l44a010* ai =
        component && fn_710009d50c(component->vf_0x0(), fn_710044e708()) ? component : nullptr;
    void* animation = self->owner->field_0x220;
    void* attacks = self->owner->field_0x2a0;
    void* navigation = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!ai || !animation || !attacks || !navigation || !target)
        return;

    switch (self->state) {
    case 2:
        if (self->owner->field_0x54 + 20.0f - self->high >= 0.0f) {
            self->state = 3;
            f32 x = target->field_0x44;
            f32 moving = Sign_l44a010(fn_7100d7be08(target).x);
            if (moving == FacingSign_l44a010(self->owner))
                x = target->field_0x44 + fn_7100d7be08(target).x * 0.4f;
            self->aim = Vector3(x + FacingSign_l44a010(self->owner) * 500.0f, self->low, 0.0f);

            f32 start = self->owner->field_0x44;
            CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &start);
            f32 end = self->owner->field_0x44;
            fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end);
            const f32 left = start + 250.0f;
            const f32 right = end - 250.0f;
            self->aim.x = self->aim.x <= left ? left : (self->aim.x >= right ? right : self->aim.x);
            {
                const Vector3 dir(self->aim.x - self->owner->field_0x44, self->aim.y - self->owner->field_0x54, 0.0f);
                CChozoCommanderAIComponent_SetDirectionAndAngleParam(reinterpret_cast<UnkCommanderAI_l45488c*>(ai),
                                                                     &dir);
            }

            // The event is set to the mask of all timeline layers.
            const u64 event = 0x1910be2ebaae6614;
            auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &event, &mask.id, false, -1.0f);
        }
        break;
    case 3: {
        UnkDashState_l44a010& dash = ai->dash;
        UnkActor* owner = self->owner;
        if (!(owner->field_0x54 - 0.1f - self->low <= 0.0f)) {
            const Vector3 from(owner->field_0x44, owner->field_0x54, owner->field_0x64);
            f32 dx = self->aim.x - from.x;
            f32 dy = self->aim.y - from.y;
            f32 dz = self->aim.z - from.z;
            dash.distance = sqrtf(dx * dx + dy * dy + dz * dz);
            break;
        }

        Vector3& goal = self->goal;
        self->field_0x70 = false;
        const Vector3 position = Position_l44a010(owner);
        f32 to_target = target->field_0x44 - position.x;
        f32 to_goal = Sign_l44a010(goal.x - position.x);
        const Vector3 dir(to_target >= 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f);
        UnkDashQuery_l44a010 query(dir);
        fn_71006f4b0c(navigation, &query, 0);
        {
            UnkActor* actor = self->owner;
            const Vector3 angles = ((Vector3(*)(const Vector3&))fn_710007a7f0)(dir);
            reinterpret_cast<void (*)(UnkActor*, const Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &angles, true);
        }

        if (to_goal != (f32)self->side || dir.x == to_goal) {
            auto* attack = reinterpret_cast<UnkDashAttack_l44a010*>(
                CHyperDashAttackAction_GetNamedOrCurrentAttack(reinterpret_cast<UnkHyperDashNode_ovb0095*>(self)));
            if (attack) {
                dash.can_hit = false;
                bool reached = attack->vf_0xe8(goal);
                dash.can_hit = true;
                if (reached) {
                    f32 left = goal.x - position.x;
                    if (Sign_l44a010(left) == Sign_l44a010(to_target) &&
                        __builtin_fabsf(left) >= __builtin_fabsf(to_target))
                        self->goal = position;
                }
            }
        }
        self->field_0x70 = fn_710044aae8(reinterpret_cast<UnkHyperDashAim_l44aae8*>(self));
        break;
    }
    }
}
