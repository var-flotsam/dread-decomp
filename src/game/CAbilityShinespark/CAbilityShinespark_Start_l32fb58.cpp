// CAbilityShinespark's unit: starts a spark. Picks the spark direction and animation action from the
// direction's state, turns the actor round when it faces away, sends the action to the animation
// component and re-links the ability to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkSmShinespark_A1_b64;

struct UnkInputDir_l32fb58 {
    u8 pad_0x0[0x9ec];
    Vector3 dir;  // 0x9ec
};

struct UnkFacing_l32fb58 {
    u8 pad_0x0[0x58];
    Vector3 front;  // 0x58
    u8 pad_0x64[0x2325 - 0x64];
    bool use_transform;  // 0x2325
};

struct UnkShinesparkActor_l32fb58 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8(const Vector3* angles, bool apply);  // sets the rotation

    u8 pad_0x8[0x30];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1d8 - 0x78];
    UnkInputDir_l32fb58* input;           // 0x1d8
    u8 pad_0x1e0[0x1f8 - 0x1e0];
    UnkFacing_l32fb58* fallback_facing;   // 0x1f8
    u8 pad_0x200[0x208 - 0x200];
    UnkFacing_l32fb58* facing;            // 0x208
    UnkMovement_71010d08d4* movement;     // 0x210
    u8 pad_0x218[0x220 - 0x218];
    UnkWeakTarget* animation;             // 0x220
};
static_assert(__builtin_offsetof(UnkShinesparkActor_l32fb58, animation) == 0x220, "");

struct UnkShinesparkLink_l32fb58 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32fb58* actor;  // 0x30
};

// Listens to an animation component through its weak handle.
struct UnkAnimationLink_l32fb58 {
    u8 pad_0x0[0x18];
    UnkWeakRef ref;  // 0x18

    // Stops listening to what the handle refers to, and drops the handle.
    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkShinespark_l32fb58 {
    u8 pad_0x0[0xc0];
    UnkShinesparkLink_l32fb58* link;  // 0xc0
    u8 pad_0xc8[0x398 - 0xc8];
    f32 field_0x398;
    bool no_input;  // 0x39c
    u8 pad_0x39d[0x3ac - 0x39d];
    Vector3 dir;  // 0x3ac
    UnkAnimationLink_l32fb58 animation_link;  // 0x3b8
    u8 pad_0x3d8[0x3fc - 0x3d8];
    u32 field_0x3fc;
    u8 pad_0x400[0x440 - 0x400];
    bool field_0x440;
    u8 pad_0x441[0x458 - 0x441];
    Vector3 start_pos;  // 0x458
};
static_assert(__builtin_offsetof(UnkShinespark_l32fb58, start_pos) == 0x458, "");

void CAbilityShinespark_SnapDirectionToTunableAngle(UnkSmShinespark_A1_b64* self, const CVector3D& dir);
__attribute__((visibility("hidden"))) extern const UnkMovementVec_71010d08d4 g_unk_7101648e68;
extern const u64 g_unk_7101648ea8;  // reached through the GOT

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// Which way the actor faces: from its facing object, else from the fallback, else nothing.
static inline Vector3 Front(const UnkShinesparkActor_l32fb58* actor) {
    if (UnkFacing_l32fb58* facing = actor->facing) {
        if (facing->use_transform || fn_71009e1310(facing)) {
            const base::math::Matrix44& m = fn_710002614c(&actor->transform);
            return {m.m[2], m.m[6], m.m[10]};
        }
        return facing->front;
    }
    if (const UnkFacing_l32fb58* fallback = actor->fallback_facing)
        return fallback->front;
    return {0.0f, 0.0f, 0.0f};
}

// CLEANUP(steering): goto: keeps the two calls' arguments in four stack slots of their own
void fn_710032fb58(UnkShinespark_l32fb58* self) {
    self->field_0x398 = -1.0f;
    self->field_0x3fc = 0;
    self->field_0x440 = false;
    const base::math::Matrix44& transform = self->link->actor->transform;
    f32 pos_x = transform.m[3];
    f32 pos_y = transform.m[7];
    f32 pos_z = transform.m[11];
    self->start_pos.x = pos_x;
    self->start_pos.y = pos_y;
    self->start_pos.z = pos_z;

    const Vector3& input = self->link->actor->input->dir;
    Vector3 dir = input;
    if (self->no_input)
        dir = Vector3(0.0f, 0.0f, 0.0f);
    CAbilityShinespark_SnapDirectionToTunableAngle(reinterpret_cast<UnkSmShinespark_A1_b64*>(self),
                                                   reinterpret_cast<const CVector3D&>(dir));

    u64 action;
    Vector3 spark_dir;
    bool vertical = false;
    switch (fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self), reinterpret_cast<const UnkDirOut_b56*>(&dir))) {
    default:
        action = 0xad06f6ff870eff0a;
        spark_dir.y = 1.0f;
        vertical = true;
        break;
    case 2:
        action = 0x785b5322be9bed25;
        spark_dir.y = 1.0f;
        break;
    case 3:
        action = 0x6a12225caf72472a;
        spark_dir.y = 1.0f;
        break;
    case 4:
        action = 0x49c5de39ac5ba9df;
        spark_dir.y = 0.0f;
        break;
    case 5:
        action = 0x841c1e116cc65d32;
        spark_dir.y = 0.0f;
        break;
    case 6:
        action = 0x492d641390b8309a;
        spark_dir.y = -1.0f;
        break;
    case 7:
        action = 0x83b6135cdf68c542;
        spark_dir.y = -1.0f;
        break;
    case 8:
        action = 0xacde2fa3bce902c0;
        spark_dir.y = -1.0f;
        vertical = true;
        break;
    }
    if (vertical)
        spark_dir.x = 0.0f;
    else
        spark_dir.x = Sign(dir.x);
    spark_dir.z = 0.0f;
    self->dir = spark_dir;

    UnkShinesparkActor_l32fb58* actor = self->link->actor;
    UnkFacing_l32fb58* facing = actor->facing;
    Vector3 front = Front(actor);
    f32 dir_x = self->dir.x;
    if (front.x * dir_x + front.y * self->dir.y + front.z * self->dir.z < -0.001f) {
        Vector3 angles(0.0f, Sign(dir_x) * 1.5707964f, 0.0f);
        actor->vf_0xd8(&angles, true);
    }

    const u64 track = 0xf4061ff25a2163d6;
    UnkWeakTarget* target;
    if (!facing)
        // This jump and the next each skip a pair of arguments, so all four keep stack slots of their own.
        goto without_body;
    target = actor->animation;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, action, track, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);
    // Skips the second pair of arguments.
    goto sent;

without_body:
    fn_71010d08d4(self->link->actor->movement, &g_unk_7101648e68, true);
    target = self->link->actor->animation;
    base::reflection::UnkReflTypeIdArg plain_mode;
    plain_mode.id = 0;
    base::reflection::UnkReflTypeIdArg plain_mask;
    plain_mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, action, track, &plain_mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &plain_mask);

sent:
    self->animation_link.Attach(actor->animation);
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->link->actor), &g_unk_7101648ea8);
}
