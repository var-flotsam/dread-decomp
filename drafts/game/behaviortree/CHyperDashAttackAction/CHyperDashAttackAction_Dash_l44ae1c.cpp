// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): starts the dash proper. Sends the
// owner's effect sink a block, plays the dash action that fits the facing, hooks the node's callback link to
// the animation's target and moves to state 4. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern u64 g_unk_71016496b0;
extern u64 g_unk_71016496b8;
u32 fn_710044b640(char* p0, char* p1);

// The block sent to the effect sink (vtable g_unk_7101a24db8), with its limit at +0x10 set.
struct UnkDashEffect_l44ae1c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[3];
    f32 limit;
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
    u8 pad_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    u8 field_0x44[13];
    u8 pad_0x51;
    u8 field_0x52;
};

struct UnkDashActor_l44ae1c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x218 - 0x78];
    UnkEffectSink* sink;
    UnkWeakTarget* track;
};

struct UnkDashLink_l44ae1c {
    u8 pad_0x0[8];
    void* object;
    u32 (*callback)(char*, char*);
};

struct UnkHyperDashAction_l44ae1c {
    u8 pad_0x0[0x18];
    UnkDashActor_l44ae1c* actor;
    u8 pad_0x20[0x6c - 0x20];
    u32 state;
    u8 pad_0x70[0x80 - 0x70];
    s32 dir;
    u8 pad_0x84[4];
    UnkDashLink_l44ae1c link;
    UnkWeakRef handle;
};

static inline s32 Sign_l44ae1c(f32 x) {
    return (x > 0.0f) - (x < 0.0f);
}

void fn_710044ae1c(UnkHyperDashAction_l44ae1c* self) {
    UnkDashEffect_l44ae1c effect;
    if (UnkEffectSink* sink = self->actor->sink) {
        effect.field_0xc = 0;
        __builtin_memset(effect.field_0x18, 0, 13);
        __builtin_memset(effect.field_0x28, 0, 13);
        effect.vtable = g_unk_7101a24db8 + 2;
        effect.field_0x3d = 0;
        effect.field_0x3f = 0;
        effect.field_0x41 = 0;
        effect.field_0x52 = 0;
        __builtin_memset(effect.field_0x44, 0, 13);
        effect.field_0x38 = 1;
        effect.limit = 3.40282347e+38f;
        effect.field_0x14 = 1;
        fn_71010c7e6c(sink, &effect, 1);
    }

    f32 dir = self->dir;
    const base::math::Matrix44& transform = fn_710002614c(&self->actor->transform);
    u64 action = (f32)Sign_l44ae1c(transform.m[2]) == dir ? g_unk_71016496b0 : g_unk_71016496b8;
    UnkSpitSend(self->actor->track, action, 0xf4061ff25a2163d6);

    self->link.object = self;
    self->link.callback = fn_710044b640;
    UnkWeakTarget* track = self->actor->track;
    UnkDashLink_l44ae1c* link = &self->link;
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
    if (track) {
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
    self->state = 4;
}
