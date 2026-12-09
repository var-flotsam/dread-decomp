// CAbilityShinespark's unit: starts a spark. Picks the spark direction and animation action from the
// direction's state, turns the actor round when it faces away, sends the action to the animation
// component and re-links the ability to it. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2523.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkVec_l32fb58 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkInputDir_l32fb58 {
    u8 pad_0x0[0x9ec];
    UnkVec_l32fb58 dir;  // 0x9ec
};

struct UnkFacing_l32fb58 {
    u8 pad_0x0[0x58];
    UnkVec_l32fb58 front;  // 0x58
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
    virtual void vf_0xd8(const UnkVec_l32fb58* angles, bool apply);  // sets the rotation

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

struct UnkShinespark_l32fb58 {
    u8 pad_0x0[0xc0];
    UnkShinesparkLink_l32fb58* link;  // 0xc0
    u8 pad_0xc8[0x398 - 0xc8];
    f32 field_0x398;
    bool no_input;  // 0x39c
    u8 pad_0x39d[0x3ac - 0x39d];
    UnkVec_l32fb58 dir;  // 0x3ac
    u8 listener[0x18];   // 0x3b8
    UnkWeakRef animation_ref;  // 0x3d0
    u8 pad_0x3d8[0x3fc - 0x3d8];
    u32 field_0x3fc;
    u8 pad_0x400[0x440 - 0x400];
    bool field_0x440;
    u8 pad_0x441[0x458 - 0x441];
    UnkVec_l32fb58 start_pos;  // 0x458
};
static_assert(__builtin_offsetof(UnkShinespark_l32fb58, start_pos) == 0x458, "");

void CAbilityShinespark_SnapDirectionToTunableAngle(UnkShinespark_b56* self, UnkDirOut_b56* dir);
__attribute__((visibility("hidden"))) extern const UnkMovementVec_71010d08d4 g_unk_7101648e68;
extern const u64 g_unk_7101648ea8;  // reached through the GOT

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// The spark direction in the plane: (x, y, 0).
inline void SetDir(UnkVec_l32fb58* dir, f32 x, f32 y) {
    dir->y = y;
    dir->x = x;
    dir->z = 0.0f;
}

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

    const UnkVec_l32fb58& input = self->link->actor->input->dir;
    UnkVec_l32fb58 dir;
    dir.x = input.x;
    dir.y = input.y;
    dir.z = input.z;
    if (self->no_input) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
    CAbilityShinespark_SnapDirectionToTunableAngle(reinterpret_cast<UnkShinespark_b56*>(self), reinterpret_cast<UnkDirOut_b56*>(&dir));

    u64 action;
    UnkVec_l32fb58 spark_dir;
    switch (fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self), reinterpret_cast<const UnkDirOut_b56*>(&dir))) {
    case 2:
        action = 0x785b5322be9bed25;
        SetDir(&spark_dir, Sign(dir.x), 1.0f);
        break;
    case 3:
        action = 0x6a12225caf72472a;
        SetDir(&spark_dir, Sign(dir.x), 1.0f);
        break;
    case 4:
        action = 0x49c5de39ac5ba9df;
        SetDir(&spark_dir, Sign(dir.x), 0.0f);
        break;
    case 5:
        action = 0x841c1e116cc65d32;
        SetDir(&spark_dir, Sign(dir.x), 0.0f);
        break;
    case 6:
        action = 0x492d641390b8309a;
        SetDir(&spark_dir, Sign(dir.x), -1.0f);
        break;
    case 7:
        action = 0x83b6135cdf68c542;
        SetDir(&spark_dir, Sign(dir.x), -1.0f);
        break;
    case 8:
        action = 0xacde2fa3bce902c0;
        SetDir(&spark_dir, 0.0f, -1.0f);
        break;
    default:
        action = 0xad06f6ff870eff0a;
        SetDir(&spark_dir, 0.0f, 1.0f);
        break;
    }
    self->dir = spark_dir;

    UnkShinesparkActor_l32fb58* actor = self->link->actor;
    UnkFacing_l32fb58* facing = actor->facing;
    f32 fx;
    f32 fy;
    f32 fz;
    if (facing) {
        if (facing->use_transform || fn_71009e1310(facing)) {
            const base::math::Matrix44& m = fn_710002614c(&actor->transform);
            fx = m.m[2];
            fy = m.m[6];
            fz = m.m[10];
        } else {
            fx = facing->front.x;
            fy = facing->front.y;
            fz = facing->front.z;
        }
    } else if (UnkFacing_l32fb58* fallback = actor->fallback_facing) {
        fx = fallback->front.x;
        fy = fallback->front.y;
        fz = fallback->front.z;
    } else {
        fx = fy = fz = 0.0f;
    }

    f32 dir_x = self->dir.x;
    if (fx * dir_x + fy * self->dir.y + fz * self->dir.z < -0.001f) {
        UnkVec_l32fb58 angles;
        angles.x = 0.0f;
        angles.y = Sign(dir_x) * 1.5707964f;
        angles.z = 0.0f;
        actor->vf_0xd8(&angles, true);
    }

    const u64 kind = 0xf4061ff25a2163d6;
    if (facing) {
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(actor->animation, action, kind, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);
    } else {
        fn_71010d08d4(self->link->actor->movement, &g_unk_7101648e68, true);
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(self->link->actor->animation, action, kind, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    }

    UnkWeakTarget* animation = actor->animation;
    if (self->animation_ref.handle) {
        if (self->animation_ref.handle->target)
            fn_710117b3f0(self->animation_ref.handle->target, self->listener);
        ResetRef(&self->animation_ref.handle);
    }
    if (animation) {
        fn_7100316018(animation, &self->animation_ref);
        WeakHandle* handle = self->animation_ref.handle;
        fn_710117b3e8(handle ? handle->target : nullptr, self->listener);
    }
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->link->actor), &g_unk_7101648ea8);
}
