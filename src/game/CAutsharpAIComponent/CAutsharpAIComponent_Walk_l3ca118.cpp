// CAutsharpAIComponent unit: the walk step (timers, stuck-position record, speed blend and movement).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CMovementComponent.h"
#include "game/UnkAutsharpAI_b0117.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkAutsharpAI_l3cb720;

bool fn_71003cb720(UnkAutsharpAI_l3cb720* self);

struct UnkMovement_l3ca118 {
    u8 pad_0x0[0x1d8];
    base::math::Vector3 velocity;  // 0x1d8
};

static inline bool Near_l3ca118(f32 a, f32 b) {
    return a - 10.0f <= b && b <= a + 10.0f;
}

static inline s32 Sign_l3ca118(f32 x) {
    return (x > 0.0f) - (x < 0.0f);
}

static inline f32 Blend_l3ca118(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = (1.0f - t) * from;
    return to * t + rest;
}

void fn_71003ca118(UnkAutsharpAI_b0117* self, f32 dt) {
    self->field_0x14785 = fn_71003cb720(reinterpret_cast<UnkAutsharpAI_l3cb720*>(self));
    fn_71003ca8a8(self, dt);
    self->field_0x14798 += dt;
    if (self->field_0x14798 >= 0.1f) {
        self->field_0x14798 = 0.0f;
        base::math::Vector3 pos = self->owner->xform.GetTranslation();
        if (!Near_l3ca118(pos.x, self->field_0x1479c.x) || !Near_l3ca118(pos.y, self->field_0x1479c.y) ||
            !Near_l3ca118(pos.z, self->field_0x1479c.z))
            self->field_0x1479c = pos;
    }
    UnkMovement_l3ca118* movement = static_cast<UnkMovement_l3ca118*>(self->owner->field_0x218);
    if (self->field_0x1473c) {
        self->field_0x14744 += dt;
        if (self->field_0x14744 >= self->field_0x14740) {
            self->field_0x1473c = false;
            self->field_0x14744 = 0.0f;
            if (self->tuning->field_0x54c)
                self->field_0x1470b = true;
            self->field_0x14709 = true;
        }
    } else {
        self->field_0x1473c = false;
        self->field_0x14744 = 0.0f;
    }
    if (self->field_0x14709)
        fn_71003caa58(self);
    if (self->field_0x147a8) {
        self->field_0x147a8 = false;
        if (movement) {
            base::math::Vector3 velocity = movement->velocity;
            velocity.x = self->tuning->GetSpeed(self->owner) * 0.5f * Sign_l3ca118(self->field_0x14760.x);
            velocity.y = self->tuning->GetSpeed(self->owner);
            fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                          reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
        }
    }
    f32 from = self->tuning->GetSpeed(self->owner) * self->field_0x1472c;
    f32 to = self->tuning->GetSpeed(self->owner);
    f32 speed = Blend_l3ca118(from, to, self->field_0x14730 / self->field_0x14738);
    if (self->field_0x1470b) {
        self->field_0x14734 += 50.0f;
        speed += self->field_0x14734;
    }
    self->field_0x14730 =
        self->field_0x14730 < self->field_0x14738 ? self->field_0x14730 + dt : self->field_0x14738;
    fn_71003ca6e4(self, dt, speed);
    fn_71003cb148(self);
}
