// CBigkranXSpitAttack: state 1's update. Reports whether the attack should go on to the next
// state: when the target has been behind the owner for too long (the timer at +0xe0), when it is out of
// range, or when the owner is not held (fn_7100d7bea0) and a value of its AI is above the data's; unless the
// owner's current action doesn't let an attack be aborted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSpitOwnerTarget_3f28c8 {
    u8 pad_0x0[0x14f8];
    f32 field_0x14f8;
};

static inline CVector3D Pos_l3f28c8(const UnkActor& a) {
    CVector3D p = {a.field_0x44, a.field_0x54, a.field_0x64};
    return p;
}

static inline f32 Square_l3f28c8(const f32& v) {
    return v * v;
}

// Whether the target is behind the owner, given how far ahead it is; the timer runs only while it is.
static inline bool UpdateTimeBehind_l3f28c8(UnkSpitAttack* self, f32 ahead, f32 delta) {
    if (ahead < -0.001f) {
        if (self->field_0xe0 >= 0.001f)
            self->field_0xe0 -= delta;
        return true;
    }
    self->field_0xe0 = self->field_0x28->field_0xf0;
    return false;
}

static inline const f32& RangeInFront_l3f28c8(const UnkSpitAttack* self) {
    return self->field_0x28->field_0xf4;
}

static inline const f32& RangeBehind_l3f28c8(const UnkSpitAttack* self) {
    return self->field_0x28->field_0xf8;
}

static inline bool IsAbove_l3f28c8(UnkSpitAttack* self) {
    UnkSpitOwnerTarget_3f28c8* ai = static_cast<UnkSpitOwnerTarget_3f28c8*>(self->field_0x8->field_0x240);
    return ai && ai->field_0x14f8 > self->field_0x28->field_0xfc;
}

bool fn_71003f28c8(UnkSpitAttack* self, f32 delta) {
    if (!self->field_0x8)
        return false;
    UnkActor* target = fn_7100d7c990(self->field_0x8);
    if (!target || !self->field_0x28)
        return false;
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->field_0x8->field_0x38));
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    CVector3D offset = Pos_l3f28c8(*target) - Pos_l3f28c8(*self->field_0x8);

    const bool behind = UpdateTimeBehind_l3f28c8(self, Dot(forward, offset), delta);
    u32 result = false;
    if (behind && self->field_0xe0 < 0.001f) {
        self->field_0xe0 = 0.0f;
        result = true;
    } else if (LengthSq(offset) > Square_l3f28c8(behind ? RangeBehind_l3f28c8(self) : RangeInFront_l3f28c8(self))) {
        result = true;
    }
    if (!result && !fn_7100d7bea0(self->field_0x8, true) && IsAbove_l3f28c8(self))
        result = true;

    UnkActor* owner = self->field_0x8;
    auto* animation = owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    if (result && animation && !fn_710117b348(animation, fn_7100c0ccc8()))
        result = false;
    return result != 0;
}
