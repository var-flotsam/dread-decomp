// CBigkranXMagmaRainAttack's unit: ends the attack (state 3) once the target is out of range, or has been behind
// the owner for too long, provided the owner's current action lets an attack be aborted. Names and layouts are
// placeholders.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::CVector3D;

struct UnkMagmaRain_b59;
void CBigkranXMagmaRainAttack_SetState(UnkMagmaRain_b59* self, u32 stage);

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
};
static_assert(__builtin_offsetof(UnkMagmaRainAttack_l3ea960, time_behind) == 0x5c, "layout");

static inline CVector3D Pos(const UnkActor& a) {
    CVector3D p = {a.field_0x44, a.field_0x54, a.field_0x64};
    return p;
}

static inline f32 Square(f32 v) {
    return v * v;
}

static inline void End(UnkMagmaRainAttack_l3ea960* self) {
    CBigkranXMagmaRainAttack_SetState(reinterpret_cast<UnkMagmaRain_b59*>(self), 3);
}

void fn_71003ea960(UnkMagmaRainAttack_l3ea960* self, f32 dt) {
    if (!self->owner)
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !self->tunables)
        return;

    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    CVector3D delta = Pos(*target) - Pos(*self->owner);

    bool behind = false;
    if (Dot(forward, delta) < -0.001f) {
        behind = true;
        if (self->time_behind >= 0.001f)
            self->time_behind -= dt;
    } else {
        self->time_behind = self->tunables->max_time_behind;
    }

    bool stop;
    if (behind && self->time_behind < 0.001f) {
        self->time_behind = 0.0f;
        stop = true;
    } else {
        stop = LengthSq(delta) > Square(behind ? self->tunables->range_behind : self->tunables->range_in_front);
    }

    // The owner's character class, if there is one, has a say in whether the attack may end now.
    UnkActor* owner = self->owner;
    if (!owner) {
        if (stop)
            End(self);
        return;
    }
    auto* character = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (stop && character) {
        if (fn_710117b348(character, fn_7100c0ccc8()))
            End(self);
    } else if (stop) {
        End(self);
    }
}
