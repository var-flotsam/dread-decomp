// CGooplotJumpAttack unit: aims the jump along the direction to the AI component's target point and
// writes the signed angle between the owner's up axis and that direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CGooplotJumpAttack.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

// The string id of the angle value, reached PC-relative.
struct UnkGooplotKeys_ovb0123;

struct UnkGooplotAimAI_l59531c {
    u8 pad_0x0[0x1500];
    base::math::CVector3D target;  // 0x1500
};

struct UnkGooplotAim_l59531c {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x54];
    base::math::CVector3D dir;  // 0x64
};
static_assert(__builtin_offsetof(UnkGooplotAim_l59531c, dir) == 0x64, "UnkGooplotAim_l59531c layout");

// One column of a matrix, copied word by word as base::math::Vector3 is.
struct UnkAxis_l59531c {
    f32 x, y, z;
    UnkAxis_l59531c(const base::math::Matrix44& m, u32 column) {
        ((a_u32*)this)[0] = ((const a_u32*)m.m)[column];
        ((a_u32*)this)[1] = ((const a_u32*)m.m)[column + 4];
        ((a_u32*)this)[2] = ((const a_u32*)m.m)[column + 8];
    }
};

inline bool IsNear_l59531c(const f32& value, const f32& other) {
    const f32 eps = 0.001f;
    return value + eps >= other && value - eps <= other;
}

// CLEANUP(steering): offset-form: the matrix column is copied word by word, as base::math::Vector3 is
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710059531c(UnkGooplotJump_ovb0123* attack, u32 arg) {
    UnkGooplotAim_l59531c* self = reinterpret_cast<UnkGooplotAim_l59531c*>(attack);

    const UnkAxis_l59531c up(
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)), 1);
    const base::math::Matrix44& fwd_m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32 fx = fwd_m.m[2];
    f32 fy = fwd_m.m[6];
    f32 fz = fwd_m.m[10];

    base::math::CVector3D point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    UnkActor* owner = self->owner;
    const base::math::CVector3D target = static_cast<UnkGooplotAimAI_l59531c*>(owner->field_0x240)->target;
    base::math::CVector3D to = base::math::Normalized(
        target - base::math::CVector3D{owner->field_0x44, owner->field_0x54, owner->field_0x64});
    bool clear = fn_710059462c(reinterpret_cast<UnkGooplotJumpAttack*>(self), &point);

    bool unset = IsNear_l59531c(self->dir.x, g_unk_710164779c.x) && IsNear_l59531c(self->dir.y, g_unk_710164779c.y) &&
                 IsNear_l59531c(self->dir.z, g_unk_710164779c.z);
    if (unset || (clear && to.x * up.x + to.y * up.y + to.z * up.z > 0.0f)) {
        self->dir.x = to.x;
        self->dir.y = to.y;
        self->dir.z = to.z;
    }

    const base::math::CVector3D& d = self->dir;
    f32 dot = d.x * up.x + d.y * up.y + d.z * up.z;
    f32 cosine = dot / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) * sqrtf(d.x * d.x + d.y * d.y + d.z * d.z));
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        angle = 3.14159265f;
    else
        angle = acosf(cosine);
    const f32 limit = 1.4707963f;  // A tenth short of a quarter turn.
    angle = angle < limit ? angle : limit;

    f32 side = fx * d.x + fy * d.y + fz * d.z;
    s32 sign = (side < 0.0f) - (side > 0.0f);
    angle *= sign;

    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80),
                  *reinterpret_cast<const base::global::CStrId*>(&g_unk_71726e7000), angle);
}
