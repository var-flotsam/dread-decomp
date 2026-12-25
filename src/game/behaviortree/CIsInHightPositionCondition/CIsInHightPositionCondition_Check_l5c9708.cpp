// behaviortree::CIsInHightPositionCondition's unit (tools/tu_map.py unit 890): the condition's check of the
// owner's target against the owner's height and facing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The condition's owner: the members of UnkActor (game/UnkActor.h) read here, with its transform typed.
struct UnkHighPositionOwner_l5c9708 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x37c - 0x94];
    f32 radius;  // 0x37c


    f32 X() const { return xform.m[0][3]; }
    f32 Y() const { return xform.m[1][3]; }
};
static_assert(__builtin_offsetof(UnkHighPositionOwner_l5c9708, radius) == 0x37c, "layout");

struct UnkHighPositionCondition_l5c9708 {
    u8 pad_0x0[0x18];
    UnkHighPositionOwner_l5c9708* owner;  // 0x18

    // The actor the owner is acting against.
    UnkActor* Target() { return fn_7100d7c990(reinterpret_cast<UnkActor*>(owner)); }
};

static inline bool IsNearlyZero(f32 v) {
    return v - 0.01f <= 0.0f && v + 0.01f >= 0.0f;
}

// With the owner's up axis level, true when the target is below the owner's top or within 200 of it on x; with
// the axis pointing down, true when the target is below the top.
bool fn_71005c9708(UnkHighPositionCondition_l5c9708* self) {
    if (!self->owner)
        return false;
    UnkActor* enemy = self->Target();
    if (enemy && IsNearlyZero(self->owner->xform.GetMatrix().m[5])) {
        f32 target_y = self->Target()->field_0x54;
        f32 top = self->owner->Y() + self->owner->radius;
        UnkActor* target = self->Target();
        if (target_y < top)
            return true;
        f32 x = self->owner->X();
        if (target->field_0x44 < x + 200.0f || target->field_0x44 > x - 200.0f)
            return true;
    } else if (enemy && self->owner->xform.GetMatrix().m[5] < 0.0f) {
        UnkActor* target = self->Target();
        if (target->field_0x54 < self->owner->Y() + self->owner->radius)
            return true;
    }
    return false;
}
