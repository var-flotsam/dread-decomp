// CGooplotJumpAttack unit (tools/tu_map.py): aims the jump. Takes the unit direction from the owner to the
// AI component's target point, keeps it as the jump direction when none is set yet (or when the landing
// check passes and it points along the owner's up axis), then writes the signed angle between the up axis
// and the jump direction into the animation values. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CGooplotJumpAttack.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkGooplotKeys_ovb0123;
extern UnkGooplotKeys_ovb0123* g_unk_71726e7000 __attribute__((visibility("hidden")));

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

static inline bool IsNear(f32 value, f32 other) {
    const f32 eps = 0.001f;
    return value + -eps <= other && value + eps >= other;
}

void fn_710059531c(UnkGooplotJump_ovb0123* attack, u32 arg) {
    UnkGooplotAim_l59531c* self = reinterpret_cast<UnkGooplotAim_l59531c*>(attack);

    const base::math::Matrix44& up_m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    const base::math::Vector3 axis(up_m.m[1], up_m.m[5], up_m.m[9]);
    const base::math::Vector3 up = axis;
    const base::math::Matrix44& fwd_m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32 fx = fwd_m.m[2];
    f32 fy = fwd_m.m[6];
    f32 fz = fwd_m.m[10];

    base::math::CVector3D point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    UnkActor* owner = self->owner;
    const base::math::CVector3D& target = static_cast<UnkGooplotAimAI_l59531c*>(owner->field_0x240)->target;
    f32 tx = target.x - owner->field_0x44;
    f32 ty = target.y - owner->field_0x54;
    f32 tz = target.z - owner->field_0x64;
    f32 inv = 1.0f / (sqrtf(tx * tx + ty * ty + tz * tz) + 0.0001f);
    tx *= inv;
    ty *= inv;
    tz *= inv;
    bool clear = fn_710059462c(reinterpret_cast<UnkGooplotJumpAttack*>(self), &point);

    const base::math::CVector3D& zero = g_unk_710164779c;
    bool unset = IsNear(self->dir.x, zero.x) && IsNear(self->dir.y, zero.y) && IsNear(self->dir.z, zero.z);
    if (unset || (clear && tx * up.x + ty * up.y + tz * up.z > 0.0f)) {
        self->dir.x = tx;
        self->dir.y = ty;
        self->dir.z = tz;
    }

    const base::math::CVector3D& d = self->dir;
    f32 dot = d.x * up.x + d.y * up.y + d.z * up.z;
    f32 cosine = dot / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) *sqrtf(d.x * d.x + d.y * d.y + d.z * d.z));
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        angle = 3.14159265f;
    else
        angle = acosf(cosine);
    const f32 limit = 1.4708f;
    angle = angle < limit ? angle : limit;

    f32 side = fx * d.x + fy * d.y + fz * d.z;
    s32 sign = (side < 0.0f) - (side > 0.0f);

    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80),
                  *reinterpret_cast<const base::global::CStrId*>(&g_unk_71726e7000), angle * sign);
}
