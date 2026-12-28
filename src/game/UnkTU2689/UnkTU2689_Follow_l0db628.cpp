// Unit 2689 (CPlayerMovement hint): turns the movement to follow the yaw of the shape it hangs on (+0x128)
// and, when that shape is round (kind 2), sets the velocity at +0x1e4 that reaches the held point of its rim
// in dt. Returns the yaw change, or 0 when there was nothing to follow.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkSamusMovement_l9e13b4;

struct UnkGeometry_l0db628 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // 0x18
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8
};
static_assert(__builtin_offsetof(UnkGeometry_l0db628, radius) == 0xa8, "layout");

struct UnkCollider_l0db628 {
    u8 pad_0x0[0x158];
    UnkGeometry_l0db628* geometry;
};

struct UnkContact_l0db628 {
    u8 pad_0x0[0x10];
    UnkCollider_l0db628* collider;
};

// What the movement hangs on.
struct UnkHold_l0db628 {
    UnkContact_l0db628* contact;  // 0x0
    u8 pad_0x8[0xc];
    Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    Vector3 offset;  // 0x2c
};

struct UnkMovement_l0db628 {
    u8 pad_0x0[0x128];
    UnkHold_l0db628 hold;  // 0x128
    u8 pad_0x160[0x84];
    Vector3 velocity;  // 0x1e4
    u8 pad_0x1f0[0x508];
    f32 yaw;     // 0x6f8
    f32 radius;  // 0x6fc
};
static_assert(__builtin_offsetof(UnkMovement_l0db628, velocity) == 0x1e4, "layout");
static_assert(__builtin_offsetof(UnkMovement_l0db628, yaw) == 0x6f8, "layout");

static const s32 kRoundGeometry = 2;

inline UnkGeometry_l0db628* RoundGeometry(UnkGeometry_l0db628* geometry) {
    s32 kind = geometry->GetKind();
    return geometry && kind == kRoundGeometry ? geometry : nullptr;
}

// Turns with the shape, whose transform is `matrix`.
inline f32 TurnWith(UnkMovement_l0db628* self, Matrix44 matrix, f32 dt) {
    f32 yaw = atan2f(matrix.m[5], matrix.m[1]);
    f32 delta = yaw - self->yaw;
    self->yaw = yaw;

    const UnkHold_l0db628& hold = self->hold;
    f32 offset_x = hold.offset.x;
    f32 angle = delta + atan2f(hold.offset.y, offset_x);
    f32 x = cosf(angle);
    f32 y = sinf(angle);
    Vector3 direction(x, y, 0.0f);
    if (UnkGeometry_l0db628* round = RoundGeometry(self->hold.contact->collider->geometry)) {
        self->radius = round->radius;
        Vector3 center(matrix.m[3], matrix.m[7], matrix.m[11]);
        self->velocity = (center + direction * round->radius - self->hold.point) * (1.0f / dt);
        return delta;
    }
    return 0.0f;
}

f32 fn_71010db628(UnkSamusMovement_l9e13b4* movement, f32 dt) {
    UnkMovement_l0db628* self = reinterpret_cast<UnkMovement_l0db628*>(movement);
    if (self->hold.contact && self->hold.contact->collider)
        return TurnWith(self, fn_7100d36a2c(reinterpret_cast<UnkShape*>(self->hold.contact->collider)), dt);
    return 0.0f;
}
