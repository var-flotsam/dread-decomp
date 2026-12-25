// CCentralUnitAIComponent unit: turns the owner's two look-at controls toward the target at a limited speed, or puts
// them straight ahead of two of the model's nodes while a track-target track plays or the unit is nearly still.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU399.h"
#include "game/animtree/CBoneControl.h"
#include "game/animtree/CLookAtPosControl.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::reflection::CClass;

extern __attribute__((visibility("hidden"))) char g_unk_71726c40d8[];  // the first control's name
extern __attribute__((visibility("hidden"))) char g_unk_71726c40e0[];  // the second's
extern const u64 g_unk_71016493e8;                                     // the first node's name
extern const u64 g_unk_71016493f0;                                     // the second's

// A look-at control (animtree::CLookAtPosControl).
struct UnkLookAt_l4043e4 {
    virtual const CClass* refl_GetDynamicClass();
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
    virtual void Start();  // 0x78
    virtual void Stop();   // 0x80

    // Looks at the point and starts the control under `id`.
    void LookAt(const CVector3D& point, u64 id) {
        CLookAtPosControl_SetTargetPos(reinterpret_cast<UnkLookAtPosControl_b69*>(this), point, -1.0f);
        fn_71002e288c(reinterpret_cast<UnkLookAt_l3fd194*>(this), id);
        Start();
    }
};

struct UnkAnimation_l4043e4 {
    u8 pad_0x0[0x40];
    void* controls;  // 0x40: the registry of the animation controls

    UnkLookAt_l4043e4* FindLookAt(const char* name) {
        UnkLookAt_l4043e4* control = reinterpret_cast<UnkLookAt_l4043e4*>(fn_71002d57ac(controls, name));
        if (control && fn_710009d50c(control->refl_GetDynamicClass(), fn_71002e6474()))
            return control;
        return nullptr;
    }
};

struct UnkCentralUnitAI_l4043e4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x10d8];
    f32 field_0x1110;
    u8 pad_0x1114[0x135e8];
    CVector3D look_points[2];  // 0x146fc
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4043e4, field_0x1110) == 0x1110, "layout");
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4043e4, look_points) == 0x146fc, "layout");

// One row of a transform, copied word by word like base::math::Vector3.
struct UnkRow_l4043e4 {
    f32 x, y, z, w;
    UnkRow_l4043e4(const UnkRow_l4043e4& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
        ((a_u32*)this)[3] = ((const a_u32*)&o)[3];
    }
};

// An actor's transform (UnkActor +0x38); each row's w is the translation.
struct UnkTransform_l4043e4 {
    UnkRow_l4043e4 row_x;
    UnkRow_l4043e4 row_y;
    UnkRow_l4043e4 row_z;
};

static inline bool IsNearlyStill(f32 speed) {
    return !(speed > 0.5f);
}

// Moves `value` toward `target` by `step` at most.
inline void Approach_l4043e4(f32& value, const f32& target, f32 step) {
    if (target > value) {
        f32 moved = step + value;
        value = target < moved ? target : moved;
    } else {
        f32 moved = value - step;
        value = target > moved ? target : moved;
    }
}

static inline void SetIdentity(Matrix44* m) {
    *m = Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// The point `distance` along the matrix's first axis.
inline CVector3D PointAhead_l4043e4(const Matrix44& m, f32 distance) {
    CVector3D origin = {m.m[3], m.m[7], m.m[11]};
    CVector3D axis = {m.m[0], m.m[4], m.m[8]};
    return origin + axis * distance;
}

// CLEANUP(steering): offset-form: the matrix row is copied word by word, as base::math::Vector3 is
void fn_71004043e4(UnkCentralUnitAI_l4043e4* self, f32 dt) {
    UnkAnimation_l4043e4* animation = static_cast<UnkAnimation_l4043e4*>(self->owner->field_0x220);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!animation || !target)
        return;

    const UnkTransform_l4043e4 transform = *reinterpret_cast<const UnkTransform_l4043e4*>(target->field_0x38);
    const f32 goal_y = transform.row_y.w - 30.0f;
    const bool tracking =
        fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), fn_7100c54948());
    const f32 speed = self->field_0x1110;

    if (UnkLookAt_l4043e4* control = animation->FindLookAt(g_unk_71726c40d8)) {
        CVector3D& point = self->look_points[0];
        if (!(tracking || IsNearlyStill(speed))) {
            Approach_l4043e4(point.x, transform.row_x.w, dt * 750.0f);
            Approach_l4043e4(point.y, goal_y, dt * 375.0f);
            point.z = 2500.0f;
            control->LookAt(point, 0x5271138e78b344bf);
        } else {
            Matrix44 node;
            SetIdentity(&node);
            fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_71016493e8, &node, 0);
            point = PointAhead_l4043e4(node, 2500.0f);
            control->Stop();
        }
    }
    if (UnkLookAt_l4043e4* control = animation->FindLookAt(g_unk_71726c40e0)) {
        if (!(tracking || IsNearlyStill(speed))) {
            CVector3D& point = self->look_points[1];
            Approach_l4043e4(point.x, transform.row_x.w, dt * 800.0f);
            Approach_l4043e4(point.y, goal_y, dt * 800.0f);
            point.z = 1000.0f;
            control->LookAt(point, 0x77fa6b396db6b9ac);
        } else {
            Matrix44 node;
            SetIdentity(&node);
            fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_71016493f0, &node, 0);
            self->look_points[1] = PointAhead_l4043e4(node, 1000.0f);
            control->Stop();
        }
    }
}
