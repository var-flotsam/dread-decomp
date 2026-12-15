// CAutsniperShootAttack unit (tools/tu_map.py unit 576): turns the aim toward the target. Picks the target
// (the AI's check or the actor's position), measures the signed angle between the owner's up axis and the
// direction to it, steps the current aim angle (+0xac) toward it and writes it into the animation values.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkGrappleAnswer_b50;
struct UnkAutsniperTimeline_b60a2;

extern u8 g_unk_71016492a8;  // reached through the GOT
// The string ids of the two aim values, reached PC-relative.
extern char g_unk_71726bf820[] __attribute__((visibility("hidden")));

void fn_71003d6f20(UnkAutsniperTimeline_b60a2* self);
void fn_71003d7a38(UnkAutsniperTimeline_b60a2* self);

struct UnkAutsniperAim_l3d5f44 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    Vector3 origin;  // 0x58
    Vector3 side;    // 0x64
    Vector3 target;  // 0x70
    u8 pad_0x7c[0x30];
    f32 aim;         // 0xac
    f32 aim_target;  // 0xb0
    f32 aim_last;    // 0xb4
};
static_assert(__builtin_offsetof(UnkAutsniperAim_l3d5f44, aim_last) == 0xb4, "layout");

static inline bool CheckTarget_l3d5f44(ReflectedObject* ai, Vector3* pos, Vector3* out) {
    using Fn = bool (*)(ReflectedObject*, u32, const base::math::CVector2D*, const base::math::CVector2D*, u32, u32,
                        Vector3*, Vector3*);
    return (*reinterpret_cast<Fn**>(ai))[0x448 / 8](ai, 1, &g_unk_7101647780, &g_unk_7101647780, 3, 7, pos, out);
}

static inline bool IsNear_l3d5f44(f32 value, f32 center, f32 eps) {
    return value >= center - eps && value <= center + eps;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003d5f44(UnkAutsniperAim_l3d5f44* self, bool track, f32 dt) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32 ux = m.m[1];
    f32 uy = m.m[5];
    f32 uz = m.m[9];
    fn_710117364c(self->owner->field_0x228, reinterpret_cast<const u64*>(&g_unk_71016492a8),
                  reinterpret_cast<UnkGrappleAnswer_b50*>(&self->origin));

    if (track) {
        UnkActor* actor = fn_7100d7c990(self->owner);
        Vector3 pos(actor->field_0x44, actor->field_0x54, actor->field_0x64);
        if (CheckTarget_l3d5f44(static_cast<ReflectedObject*>(self->owner->field_0x240), &pos, &self->origin)) {
            self->target = pos;
        } else {
            UnkActor* other = fn_7100d7c990(self->owner);
            self->target = Vector3(other->field_0x44, other->field_0x54, other->field_0x64);
        }
    }

    f32 dx = self->target.x - self->origin.x;
    f32 dy = self->target.y - self->origin.y;
    f32 dz = self->target.z - self->origin.z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    dx *= inv;
    dy *= inv;
    dz *= inv;

    f32 dot = ux * dx + uy * dy + uz * dz;
    f32 cosine = dot / (sqrtf(ux * ux + uy * uy + uz * uz) * sqrtf(dx * dx + dy * dy + dz * dz));
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        angle = 3.14159265f;
    else
        angle = acosf(cosine);

    f32 side = dx * self->side.x + dy * self->side.y + dz * self->side.z;
    const f32 max_angle = 2.36f;
    angle = fabsf(angle);
    angle = angle < max_angle ? angle : max_angle;
    angle *= side >= 0.0f ? 1.0f : -1.0f;
    self->aim_target = angle;
    if (!IsNear_l3d5f44(angle, self->aim, 0.2f))
        fn_71003d7a38(reinterpret_cast<UnkAutsniperTimeline_b60a2*>(self));

    ReflectedObject* movement = static_cast<ReflectedObject*>(self->owner->field_0x1f0);
    bool locked = movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()) &&
                  fn_71010cc3a4(movement) == 4;
    f32 speed;
    if (!locked && track)
        speed = 3.14159265f;
    else
        speed = 6.28318531f;

    f32 aim = self->aim;
    if (aim > angle) {
        aim -= speed * dt;
        self->aim = aim;
        if (aim < angle) {
            aim = angle;
            self->aim = angle;
        }
    } else if (aim < angle) {
        aim += speed * dt;
        self->aim = aim;
        if (aim > angle) {
            aim = angle;
            self->aim = angle;
        }
    }

    self->aim_last = aim;
    if (aim > 1.83f) {
        self->aim = 1.83f;
        aim = 1.83f;
    } else if (aim < -2.36f) {
        self->aim = -2.36f;
        aim = -2.36f;
    }

    if (IsNear_l3d5f44(angle, aim, 0.08f))
        fn_71003d6f20(reinterpret_cast<UnkAutsniperTimeline_b60a2*>(self));

    const base::global::CStrId* ids = reinterpret_cast<const base::global::CStrId*>(g_unk_71726bf820);
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80), ids[0], self->aim);
    anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80), ids[1], self->aim);
}
