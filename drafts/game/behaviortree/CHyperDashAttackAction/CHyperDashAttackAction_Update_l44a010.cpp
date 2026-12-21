// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): the dash's update. State 2 waits for
// the owner to rise to the band, then aims the commander at a point beside the target; state 3 steers toward
// that point and checks the attack's reach. Names and layouts are placeholders.
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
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

struct UnkCommanderAI_l45488c;
struct UnkTimelineComponent;
void CChozoCommanderAIComponent_SetDirectionAndAngleParam(UnkCommanderAI_l45488c* self, const base::math::Vector3* dir);
bool fn_710044aae8(void* self);

struct UnkDashCommander_l44a010 {
    void** vtable;
    u8 pad_0x8[0x15ed0 - 0x8];
    bool field_0x15ed0;
    u8 pad_0x15ed1[0xf];
    f32 field_0x15ee0;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkDashCommander_l44a010*)>(vtable[0])(this);
    }
};

struct UnkDashQuery_l44a010 {
    void** vtable;
    base::math::Vector3 dir;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const base::math::Vector3& d) {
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

struct UnkDashAttack_l44a010 {
    void** vtable;
    bool vf_0xe8(f32* pos) {
        return reinterpret_cast<bool (*)(UnkDashAttack_l44a010*, f32*)>(vtable[0xe8 / 8])(this, pos);
    }
};

struct UnkHyperDashUpdate_l44a010 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    u32 state;  // 0x6c
    bool field_0x70;
    u8 pad_0x71[3];
    f32 reach[3];  // 0x74
    s32 side;      // 0x80
    u8 pad_0x84[0xa8 - 0x84];
    f32 low;   // 0xa8
    f32 high;  // 0xac
    f32 aim[3];  // 0xb0
};

static inline f32 Sign_l44a010(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline const base::math::Matrix44& Xform_l44a010(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

void fn_710044a010(UnkHyperDashUpdate_l44a010* self) {
    auto* ai = static_cast<UnkDashCommander_l44a010*>(self->owner->field_0x240);
    UnkDashCommander_l44a010* commander =
        ai && fn_710009d50c(ai->vf_0x0(), fn_710044e708()) ? ai : nullptr;
    void* anim = self->owner->field_0x220;
    void* timeline = self->owner->field_0x2a0;
    void* steering = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!commander || !anim || !timeline || !steering || !target)
        return;

    switch (self->state) {
    case 2:
        break;
    case 3: {
        UnkActor* owner = self->owner;
        if (owner->field_0x54 + -0.1f - self->low > 0.0f) {
            f32 dx = self->aim[0] - owner->field_0x44;
            f32 dy = self->aim[1] - owner->field_0x54;
            f32 dz = self->aim[2] - owner->field_0x64;
            commander->field_0x15ee0 = sqrtf(dx * dx + dy * dy + dz * dz);
            return;
        }
        self->field_0x70 = false;
        f32 px = owner->field_0x44;
        f32 py = owner->field_0x54;
        f32 pz = owner->field_0x64;
        f32 toTarget = target->field_0x44 - px;
        f32 sideSign = Sign_l44a010(self->reach[0] - px);
        UnkDashQuery_l44a010 query;
        base::math::Vector3 dir(toTarget >= 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f);
        query.Set(dir);
        fn_71006f4b0c(steering, &query, 0);
        UnkActor* actor = self->owner;
        base::math::Vector3 rot =
            ((base::math::Vector3(*)(const base::math::Vector3&))fn_710007a7f0)(dir);
        reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &rot, true);
        if (sideSign == (f32)self->side && dir.x == sideSign) {
            if (auto* attack = reinterpret_cast<UnkDashAttack_l44a010*>(
                    CHyperDashAttackAction_GetNamedOrCurrentAttack(reinterpret_cast<UnkHyperDashNode_ovb0095*>(self)))) {
                commander->field_0x15ed0 = false;
                bool reached = attack->vf_0xe8(self->reach);
                commander->field_0x15ed0 = true;
                if (reached) {
                    f32 d = self->reach[0] - px;
                    if (Sign_l44a010(d) == Sign_l44a010(toTarget) && fabsf(d) >= fabsf(toTarget)) {
                        self->reach[0] = px;
                        self->reach[1] = py;
                        self->reach[2] = pz;
                    }
                }
            }
        }
        self->field_0x70 = fn_710044aae8(self);
        return;
    }
    default:
        return;
    }

    if (self->owner->field_0x54 + 20.0f - self->high < 0.0f)
        return;
    self->state = 3;
    f32 x = target->field_0x44;
    if (Sign_l44a010(fn_7100d7be08(target).x) == Sign_l44a010(Xform_l44a010(self->owner).m[2]))
        x = target->field_0x44 + fn_7100d7be08(target).x * 0.4f;
    self->aim[1] = self->low;
    self->aim[2] = 0.0f;
    self->aim[0] = x + Sign_l44a010(Xform_l44a010(self->owner).m[2]) * 500.0f;

    f32 first = self->owner->field_0x44;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(commander), &first);
    f32 second = self->owner->field_0x44;
    fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(commander), &second);
    f32 upper = first + 250.0f;
    f32 lower = second + -250.0f;
    f32 t = self->aim[0] >= lower ? lower : self->aim[0];
    self->aim[0] = self->aim[0] > upper ? t : upper;

    {
        base::math::Vector3 dir(self->aim[0] - self->owner->field_0x44, self->aim[1] - self->owner->field_0x54, 0.0f);
        CChozoCommanderAIComponent_SetDirectionAndAngleParam(reinterpret_cast<UnkCommanderAI_l45488c*>(commander), &dir);
    }
    void* ctx = self->owner->field_0x2e8;
    u64 key = 0x1910be2ebaae6614;
    u32 mask = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(ctx), &key, &mask, false, -1.0f);
}
