// CAbilityShinespark's unit: starts the spark. Resets the timer and the movement, then either aims the spark
// from the body's direction and sends the start request, or (without a body) sends the plain start action.
// Names and layouts are placeholders.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "reflected/CCharClassForbidImmediateShinesparkDownTrack.h"
#include "types.h"

struct UnkDirOut_b56 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSparkVec_l32f000 {
    f32 x, y, z;
};

struct UnkSparkTunable_l32f000 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
    u8 pad_0x30[0x1c];
    f32 field_0x4c;
};

struct UnkSparkAim_l32f000 {
    u8 pad_0x0[0xb0];
    f32 limit;
};

struct UnkSparkDirBody_l32f000 {
    u8 pad_0x0[0x9ec];
    UnkSparkVec_l32f000 dir;
};

struct UnkSparkBody_l32f000 {
    void** vtable;
    u8 pad_0x8[0x50];
    f32 field_0x58;
    u8 pad_0x5c[0x9d];
    u8 field_0xf9;
};

struct UnkSparkMover_l32f000 {
    u8 pad_0x0[0x7c];
    u32 field_0x7c;
};

struct UnkSparkActor_l32f000;

struct UnkSparkActorVtbl_l32f000 {
    u8 pad_0x0[0xd8];
    void (*vf_0xd8)(UnkSparkActor_l32f000*, const UnkSparkVec_l32f000*, bool);
};

struct UnkSparkActor_l32f000 {
    UnkSparkActorVtbl_l32f000* vtable;
    u8 pad_0x8[0x1d0];
    UnkSparkDirBody_l32f000* field_0x1d8;
    u8 pad_0x1e0[0x10];
    UnkSparkMover_l32f000* field_0x1f0;
    u8 pad_0x1f8[0x10];
    UnkSparkBody_l32f000* field_0x208;
    u8 pad_0x210[0x10];
    void* field_0x220;
    u8 pad_0x228[0x78];
    UnkCollisionContainer* field_0x2a0;
};

struct UnkSparkLink_l32f000 {
    u8 pad_0x0[0x30];
    UnkSparkActor_l32f000* actor;
};

struct UnkSparkAbility_l32f000 {
    u8 pad_0x0[0xc0];
    UnkSparkLink_l32f000* link;
    u8 pad_0xc8[0x394 - 0xc8];
    f32 timer;
    u8 pad_0x398[4];
    bool blocked;
    u8 pad_0x39d[0x428 - 0x39d];
    f32 field_0x428;
    f32 field_0x42c;
    f32 field_0x430;
    f32 field_0x434;
    u8 pad_0x438[0x450 - 0x438];
    u32 state_mask;
};

char* fn_71009b3428(char* p0);

// The request sent to the body: the action's hash, its blend time and flags.
struct UnkSparkRequest_l32f000 {
    u8 pad_0x0[8];
    u64 hash;
    ActionBlendTime blend;
    u8 pad_0x20[0xc];
    u32 flags;
    ~UnkSparkRequest_l32f000() { fn_71009b3428(reinterpret_cast<char*>(this)); }
};

bool fn_710032ec84(UnkSparkAbility_l32f000* self);
void fn_710032f35c(UnkSparkAbility_l32f000* self, const UnkSparkVec_l32f000& dir, f32 dt);
void CAbilityShinespark_SnapDirectionToTunableAngle(UnkShinespark_b56* self, UnkDirOut_b56* out);
extern const u64 g_unk_7101648ea8;
__attribute__((visibility("hidden"))) extern const UnkMovementVec_71010d08d4 g_unk_7101648e68;
extern char g_unk_71726b09a0[];

void fn_710032f000(UnkSparkAbility_l32f000* self) {
    const UnkSparkTunable_l32f000* tunable = reinterpret_cast<const UnkSparkTunable_l32f000*>(&g_tunable_ability_shinespark);
    self->timer = tunable->field_0x2c;
    UnkSparkActor_l32f000* actor = self->link->actor;
    self->blocked = false;
    UnkSparkMover_l32f000* mover = actor->field_0x1f0;
    mover->field_0x7c = 0;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(mover), &g_unk_7101648e68, true);

    UnkSparkBody_l32f000* body = actor->field_0x208;
    if (!body) {
        base::reflection::refl_EmitU32(actor->field_0x220, 0xd454a352e311098e, 0xf4061ff25a2163d6, 0, &g_action_blend_time_default,
                     &g_anim_time_ref_start);
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648ea8);
        return;
    }

    const UnkSparkVec_l32f000& facing = actor->field_0x1d8->dir;
    UnkSparkVec_l32f000 dir = {facing.x, facing.y, facing.z};
    self->field_0x428 = 1.5707964f;
    self->field_0x42c = 1.5707964f;
    self->field_0x434 = 1.5707964f;
    self->field_0x430 = tunable->field_0x4c;
    fn_710032f35c(self, dir, 0.0f);
    if (dir.z >= 0.2f) {
        f32 angle = atan2f(dir.y, __builtin_fabsf(dir.x));
        if (angle < reinterpret_cast<const UnkSparkAim_l32f000*>(&g_tunable_aim)->limit &&
            fn_710117b348(static_cast<UnkAnimationComponent*>(actor->field_0x220),
                          CCharClassForbidImmediateShinesparkDownTrack::refl_GetClass())) {
            self->blocked = true;
        } else {
            CAbilityShinespark_SnapDirectionToTunableAngle(reinterpret_cast<UnkShinespark_b56*>(self),
                                                           reinterpret_cast<UnkDirOut_b56*>(&dir));
            UnkDirOut_b56 out = {dir.x, dir.y, 1.0f};
            u32 state = fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self), &out);
            if (!(self->state_mask & (1u << state)))
                self->timer = 0.0f;
        }
    }

    bool hit = fn_710032ec84(self);
    UnkSparkRequest_l32f000 request;
    if (body->field_0xf9 == 0)
        request.hash = hit ? 0xb4749220a8f1d060 : 0xd454a352e311098e;
    else
        request.hash = hit ? 0x27af1c7e92fd4e9b : 0x54360928b043e8c7;
    request.flags |= 1;
    if (hit) {
        request.blend = g_action_blend_time_zero;
        UnkSparkVec_l32f000 turn = {0.0f, 0.0f, 0.0f};
        f32 side = body->field_0x58;
        turn.y = (f32)((s32)(side < 0.0f) - (s32)(side > 0.0f)) * 1.5707964f;
        actor->vtable->vf_0xd8(actor, &turn, true);
        request.flags |= 8;
    }
    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(body), &request);
    if (UnkCollisionObject* obj = fn_71008640a4(actor->field_0x2a0, reinterpret_cast<const base::global::CStrId*>(&g_unk_71726b09a0)))
        reinterpret_cast<void (*)(UnkSparkBody_l32f000*, UnkCollisionObject*)>(body->vtable[0x2b0 / 8])(body, obj);
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648ea8);
}
