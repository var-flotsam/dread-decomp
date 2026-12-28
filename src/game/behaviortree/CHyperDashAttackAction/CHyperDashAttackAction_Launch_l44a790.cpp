// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): launches the dash. Sets the
// height band from the commander's base height, aims it at the target, starts the effect and the dash
// action on the owner and listens to the owner's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCommanderAI_l45488c;
void CChozoCommanderAIComponent_SetDirectionAndAngleParam(UnkCommanderAI_l45488c* self, const base::math::Vector3* dir);

struct UnkParamsSmall_l44a790 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    u8 field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    u8 field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkDashCommander_l44a790 {
    void** vtable;
    u8 pad_0x8[0x15d20 - 0x8];
    f32 base_height;  // 0x15d20
    u8 pad_0x15d24[0x15ed1 - 0x15d24];
    bool field_0x15ed1;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkDashCommander_l44a790*)>(vtable[0])(this);
    }
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkDashLink_l44a790 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkHyperDashAction_l44a790 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    u32 field_0x6c;
    u8 pad_0x70[0x80 - 0x70];
    s32 side;  // 0x80
    u8 pad_0x84[4];
    UnkDashLink_l44a790 link;  // 0x88
    f32 low;   // 0xa8
    f32 high;  // 0xac
};

static inline f32 Sign_l44a790(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline const base::math::Matrix44& Xform_l44a790(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

bool fn_710044a790(UnkHyperDashAction_l44a790* self) {
    auto* ai = static_cast<UnkDashCommander_l44a790*>(self->owner->field_0x240);
    UnkDashCommander_l44a790* commander =
        ai && fn_710009d50c(ai->vf_0x0(), fn_710044e708()) ? ai : nullptr;
    void* sink = self->owner->field_0x218;
    void* anim = self->owner->field_0x220;
    UnkActor* target = fn_7100d7c990(self->owner);
    bool sent = false;
    if (!commander || !sink || !anim || !target)
        return sent;

    f32 low = commander->base_height + fn_7100977bec(static_cast<UnkFlagged*>(sink));
    f32 high = low + 800.0f;
    self->low = low;
    self->high = high;

    f32 x = target->field_0x44;
    if (Sign_l44a790(fn_7100d7be08(target).x) == Sign_l44a790(Xform_l44a790(self->owner).m[2]))
        x = target->field_0x44 + fn_7100d7be08(target).x * 0.4f;
    {
        base::math::Vector3 dir(x - self->owner->field_0x44, self->high - self->low, 0.0f);
        CChozoCommanderAIComponent_SetDirectionAndAngleParam(reinterpret_cast<UnkCommanderAI_l45488c*>(commander), &dir);
    }
    self->field_0x6c = 1;
    self->side = (s32)Sign_l44a790(Xform_l44a790(self->owner).m[2]);

    UnkParamsSmall_l44a790 params;
    params.field_0xc = 0;
    params.field_0x14 = 0;
    params.field_0x18 = {};
    params.field_0x24 = 0;
    params.field_0x28 = {};
    params.field_0x34 = 0;
    params.vtable = g_unk_7101a2e208 + 2;
    params.field_0x38 = 3;
    params.field_0x3d = 0;
    fn_71010c7e6c(static_cast<UnkEffectSink*>(sink), &params, 1);

    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    sent = CAnimationComponent_SendActionToTrack(anim, 0xd0b14e7bc107b112, 0xf4061ff25a2163d6, &mode,
                                                 &g_action_blend_time_default, &g_anim_time_ref_start, &mask);

    self->link.context = self;
    self->link.callback = fn_710044b640;
    self->link.Attach(static_cast<UnkWeakTarget*>(self->owner->field_0x220));
    if (sent)
        commander->field_0x15ed1 = false;
    return sent;
}
