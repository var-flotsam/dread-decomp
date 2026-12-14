// CBigkranXMagmaRainAttack's unit: while the actor the owner acts against is behind the owner the timer runs
// down, and once it is out or the target is out of range (and the owner's character class allows aborting the
// attack track), the attack goes to stage 3. Names and layouts are placeholders.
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
    f32 field_0xf0;  // the time allowed behind the owner
    f32 field_0xf4;  // range while in front
    f32 field_0xf8;  // range while behind
};

struct UnkMagmaRainUpdate_l3ea960 {
    void** vtable;
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkMagmaRainTunables_l3ea960* tunables;
    u8 pad_0x30[0x2c];
    f32 timer;
};
static_assert(__builtin_offsetof(UnkMagmaRainUpdate_l3ea960, timer) == 0x5c, "layout");

static inline CVector3D Pos(const UnkActor& a) {
    CVector3D p = {a.field_0x44, a.field_0x54, a.field_0x64};
    return p;
}

void fn_71003ea960(UnkMagmaRainUpdate_l3ea960* self, f32 dt) {
    if (self->owner == nullptr)
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (target == nullptr || self->tunables == nullptr)
        return;

    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    UnkActor* owner = self->owner;
    CVector3D d = Pos(*target) - Pos(*owner);
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};

    bool stop;
    if (Dot(d, forward) < -0.001f) {
        f32 timer = self->timer;
        if (timer >= 0.001f) {
            timer -= dt;
            self->timer = timer;
        }
        if (timer < 0.001f) {
            self->timer = 0.0f;
            stop = true;
        } else {
            f32 range = self->tunables->field_0xf8;
            stop = LengthSq(d) > range * range;
        }
    } else {
        self->timer = self->tunables->field_0xf0;
        f32 range = self->tunables->field_0xf4;
        stop = LengthSq(d) > range * range;
    }

    // The attack ends only where the owner's character class lets the attack track be aborted.
    if (owner != nullptr) {
        UnkAnimationComponent* track = static_cast<UnkAnimationComponent*>(owner->field_0x220);
        if ((track == nullptr) | !stop) {
            if (stop)
                CBigkranXMagmaRainAttack_SetState(reinterpret_cast<UnkMagmaRain_b59*>(self), 3);
        } else if (fn_710117b348(track, fn_7100c0ccc8())) {
            CBigkranXMagmaRainAttack_SetState(reinterpret_cast<UnkMagmaRain_b59*>(self), 3);
        }
    } else if (stop) {
        CBigkranXMagmaRainAttack_SetState(reinterpret_cast<UnkMagmaRain_b59*>(self), 3);
    }
}
