// behaviortree::CIsInHightPositionCondition's unit (tools/tu_map.py unit 890): the condition's check of the
// owner's target against the owner's height and facing. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkHighPositionCondition_l5c9708 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
};

inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

inline bool IsNearlyZero(f32 v) {
    return v + 0.01f >= 0.0f && v + -0.01f <= 0.0f;
}

// With the owner's up axis level, true when the target is below the owner's top or near it on x; with the
// axis pointing down, true when the target is below the top.
bool fn_71005c9708(UnkHighPositionCondition_l5c9708* self) {
    if (self->owner && fn_7100d7c990(self->owner)) {
        f32 up = Matrix(self->owner).m[5];
        if (up + 0.01f >= 0.0f && up + -0.01f <= 0.0f) {
            f32 target_y = fn_7100d7c990(self->owner)->field_0x54;
            f32 top = self->owner->field_0x54 + self->owner->field_0x37c;
            UnkActor* target = fn_7100d7c990(self->owner);
            if (target_y < top)
                return true;
            return target->field_0x44 < self->owner->field_0x44 + 200.0f ||
                   target->field_0x44 > self->owner->field_0x44 + -200.0f;
        }
        if (Matrix(self->owner).m[5] < 0.0f &&
            fn_7100d7c990(self->owner)->field_0x54 <
                self->owner->field_0x54 + self->owner->field_0x37c)
            return true;
    }
    return false;
}
