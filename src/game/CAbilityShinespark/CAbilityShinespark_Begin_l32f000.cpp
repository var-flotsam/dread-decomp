// CAbilityShinespark's unit: starts the spark. Resets the timer and the movement, then either aims the spark
// from the body's direction and sends the start request, or (without a body) sends the plain start action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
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

using base::math::CVector3D;
using base::math::Vector3;

struct UnkDirOut_b56 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSmShinespark_A1_b64;
struct UnkShinespark_l32ec84;

struct UnkSparkTunable_l32f000 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
    u8 pad_0x30[0x1c];
    f32 turn_time;  // 0x4c
};

struct UnkSparkAim_l32f000 {
    u8 pad_0x0[0xb0];
    f32 limit;
};

struct UnkSparkDirBody_l32f000 {
    u8 pad_0x0[0x9ec];
    Vector3 dir;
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
    void (*vf_0xd8)(UnkSparkActor_l32f000*, const Vector3&, bool);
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
    UnkAnimationComponent* animation;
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

// The request sent to the body: the action, its blend time and insert flags. fn_71009b3428 constructs one.
struct UnkSparkRequest_l32f000 {
    void** vtable;
    u64 action;            // 0x8
    ActionBlendTime time;  // 0x10
    u8 pad_0x20[0xc];
    u32 insert_flags;  // 0x2c
    u8 pad_0x30[0x18];

    UnkSparkRequest_l32f000() { fn_71009b3428(reinterpret_cast<char*>(this)); }
};
static_assert(sizeof(UnkSparkRequest_l32f000) == 0x48, "layout");

bool fn_710032ec84(UnkShinespark_l32ec84* self);
void fn_710032f35c(UnkSmShinespark_A1_b64* self, const CVector3D& dir, f32 dt);
void CAbilityShinespark_SnapDirectionToTunableAngle(UnkSmShinespark_A1_b64* self, const CVector3D& dir);
extern const u64 g_unk_7101648ea8;
__attribute__((visibility("hidden"))) extern const UnkMovementVec_71010d08d4 g_unk_7101648e68;
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09a0;

// CLEANUP(steering): goto: keeps the plain action's two arguments in stack slots of their own
void fn_710032f000(UnkSparkAbility_l32f000* self) {
    const UnkSparkTunable_l32f000* tunable = reinterpret_cast<const UnkSparkTunable_l32f000*>(&g_tunable_ability_shinespark);
    self->timer = tunable->field_0x2c;
    self->blocked = false;
    UnkSparkActor_l32f000* actor = self->link->actor;
    UnkSparkMover_l32f000* mover = actor->field_0x1f0;
    mover->field_0x7c = 0;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(mover), &g_unk_7101648e68, true);

    UnkSparkBody_l32f000* body = actor->field_0x208;
    if (body) {
        Vector3 dir = actor->field_0x1d8->dir;
        Vector3 facing = dir;
        self->field_0x428 = 1.5707964f;
        self->field_0x42c = 1.5707964f;
        self->field_0x434 = 1.5707964f;
        self->field_0x430 = tunable->turn_time;
        fn_710032f35c(reinterpret_cast<UnkSmShinespark_A1_b64*>(self), reinterpret_cast<const CVector3D&>(dir), 0.0f);
        if (facing.z >= 0.2f) {
            f32 side = __builtin_fabsf(facing.x);
            f32 angle = atan2f(facing.y, side);
            if (angle >= reinterpret_cast<const UnkSparkAim_l32f000*>(&g_tunable_aim)->limit ||
                !fn_710117b348(actor->animation,
                               CCharClassForbidImmediateShinesparkDownTrack::refl_GetClass())) {
                CAbilityShinespark_SnapDirectionToTunableAngle(reinterpret_cast<UnkSmShinespark_A1_b64*>(self),
                                                               reinterpret_cast<const CVector3D&>(dir));
                UnkDirOut_b56 out = {dir.x, dir.y, 1.0f};
                u32 state = fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self), &out);
                if (!(self->state_mask & (1u << state)))
                    self->timer = 0.0f;
            } else {
                self->blocked = true;
            }
        }

        bool hit = fn_710032ec84(reinterpret_cast<UnkShinespark_l32ec84*>(self));
        UnkSparkRequest_l32f000 request;
        if (body->field_0xf9)
            request.action = hit ? 0x27af1c7e92fd4e9b : 0x54360928b043e8c7;
        else
            request.action = hit ? 0xb4749220a8f1d060 : 0xd454a352e311098e;
        request.insert_flags |= 1;
        if (hit) {
            request.time = g_action_blend_time_zero;
            f32 heading = body->field_0x58;
            Vector3 turn(0.0f, 0.0f, 0.0f);
            turn.y = (f32)((s32)(heading < 0.0f) - (s32)(heading > 0.0f)) * 1.5707964f;
            actor->vtable->vf_0xd8(actor, turn, true);
            request.insert_flags |= 8;
        }
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(body), &request);
        if (UnkCollisionObject* obj = fn_71008640a4(actor->field_0x2a0, &g_unk_71726b09a0))
            reinterpret_cast<void (*)(UnkSparkBody_l32f000*, UnkCollisionObject*)>(body->vtable[0x2b0 / 8])(body, obj);
        // Skips the two arguments declared below, so they keep stack slots of their own.
        goto sent;
    }

    // Without a body, the plain start action.
    UnkAnimationComponent* animation;
    animation = actor->animation;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, 0xd454a352e311098e, 0xf4061ff25a2163d6, &mode,
                                          &g_action_blend_time_default, &g_anim_time_ref_start, &mask);

sent:
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648ea8);
}
