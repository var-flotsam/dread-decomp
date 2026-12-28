// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): starts the dash proper. Sends the
// owner's effect sink a block, plays the dash action that fits the facing, listens to the owner's animation
// and moves to state 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern u64 g_unk_71016496b0;
extern u64 g_unk_71016496b8;

struct UnkHyperDashAttackAction_l449e48;

// The block sent to the effect sink (vtable g_unk_7101a24db8), with its limit at +0x10 set.
struct UnkSinkParams_l44ae1c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[3];
    f32 limit;  // 0x10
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
    u8 pad_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    base::math::CVector3D field_0x44;
    u8 field_0x50;
    u8 pad_0x51;
    u8 field_0x52;
};

struct UnkDashActor_l44ae1c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x38 - sizeof(base::math::Matrix44)];
    UnkEffectSink* sink;     // 0x218
    UnkWeakTarget* animation;  // 0x220
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkDashLink_l44ae1c {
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

struct UnkHyperDashAction_l44ae1c {
    u8 pad_0x0[0x18];
    UnkDashActor_l44ae1c* actor;  // 0x18
    u8 pad_0x20[0x6c - 0x20];
    u32 state;  // 0x6c
    u8 pad_0x70[0x80 - 0x70];
    s32 side;  // 0x80
    u8 pad_0x84[4];
    UnkDashLink_l44ae1c link;  // 0x88
};

static inline f32 Sign_l44ae1c(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

void fn_710044ae1c(UnkHyperDashAttackAction_l449e48* action_self) {
    UnkHyperDashAction_l44ae1c* self = reinterpret_cast<UnkHyperDashAction_l44ae1c*>(action_self);
    UnkSinkParams_l44ae1c params;
    if (UnkEffectSink* sink = self->actor->sink) {
        params.field_0xc = 0;
        params.field_0x18 = {};
        params.field_0x24 = 0;
        params.field_0x28 = {};
        params.field_0x34 = 0;
        params.vtable = g_unk_7101a24db8 + 2;
        params.field_0x3d = 0;
        params.field_0x3f = 0;
        params.field_0x41 = 0;
        params.field_0x52 = 0;
        params.field_0x44 = {};
        params.field_0x50 = 0;
        params.field_0x38 = 1;
        params.limit = 3.40282347e+38f;
        params.field_0x14 = 1;
        fn_71010c7e6c(sink, &params, 1);
    }

    f32 side = self->side;
    f32 facing = Sign_l44ae1c(fn_710002614c(&self->actor->transform).m[2]);
    u64 other = g_unk_71016496b8;
    u64 same = g_unk_71016496b0;
    u64 action = facing == side ? same : other;
    UnkWeakTarget* animation = self->actor->animation;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);

    self->link.context = self;
    self->link.callback = fn_710044b640;
    self->link.Attach(self->actor->animation);
    self->state = 4;
}
