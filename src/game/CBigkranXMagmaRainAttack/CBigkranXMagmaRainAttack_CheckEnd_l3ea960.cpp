// CBigkranXMagmaRainAttack's unit: ends the attack (state 3) once the target is out of range, or has been behind
// the owner for too long, provided the owner's current action lets an attack be aborted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::CVector3D;

struct UnkMagmaRainAttack_A2_b69;
void CBigkranXMagmaRainAttack_SetState(UnkMagmaRainAttack_A2_b69* self, s32 state);

struct UnkMagmaRainTunables_l3ea960 {
    u8 pad_0x0[0xf0];
    f32 max_time_behind;  // 0xf0
    f32 range_in_front;   // 0xf4
    f32 range_behind;     // 0xf8
};

struct UnkMagmaRainAttack_l3ea960 {
    void** vtable;
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkMagmaRainTunables_l3ea960* tunables;  // 0x28
    u8 pad_0x30[0x2c];
    f32 time_behind;  // 0x5c, what is left of it

    f32 RangeInFront() const { return tunables->range_in_front; }
    f32 RangeBehind() const { return tunables->range_behind; }
};
static_assert(__builtin_offsetof(UnkMagmaRainAttack_l3ea960, time_behind) == 0x5c, "layout");

static inline CVector3D Pos(const UnkActor& a) {
    CVector3D p = {a.field_0x44, a.field_0x54, a.field_0x64};
    return p;
}

static inline f32 Square(f32 v) {
    return v * v;
}

// Whether the target is behind the owner, given how far ahead it is; the time left runs only while it is.
static inline bool UpdateTimeBehind(UnkMagmaRainAttack_l3ea960* self, f32 ahead, f32 dt) {
    if (ahead < -0.001f) {
        if (self->time_behind >= 0.001f)
            self->time_behind -= dt;
        return true;
    }
    self->time_behind = self->tunables->max_time_behind;
    return false;
}

void fn_71003ea960(UnkMagmaRainAttack_A2_b69* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkMagmaRainAttack_l3ea960*>(attack);
    if (!self->owner)
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !self->tunables)
        return;

    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    CVector3D delta = Pos(*target) - Pos(*self->owner);

    const bool behind = UpdateTimeBehind(self, Dot(forward, delta), dt);
    bool stop;
    if (behind && self->time_behind < 0.001f) {
        self->time_behind = 0.0f;
        stop = true;
    } else {
        stop = LengthSq(delta) > Square(behind ? self->RangeBehind() : self->RangeInFront());
    }

    // The owner's current action, if there is one, has a say in whether the attack may end now.
    UnkActor* owner = self->owner;
    auto* animation = owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    if (stop && animation)
        stop = fn_710117b348(animation, fn_7100c0ccc8());
    if (stop)
        CBigkranXMagmaRainAttack_SetState(attack, 3);
}
