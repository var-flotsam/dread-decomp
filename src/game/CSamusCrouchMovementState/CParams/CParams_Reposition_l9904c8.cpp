// CSamusCrouchMovementState::CParams unit: moves the crouch target toward its stored offset, scaled by
// how far the actor is along its crouch-reposition track (or fully when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassProcessCrouchRepositionTrack.h"
#include "types.h"

struct UnkRepositionActor_l9904c8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* field_0x220;
};

struct UnkRepositionState_l9904c8 {
    u8 pad_0x0[0x30];
    UnkRepositionActor_l9904c8* field_0x30;
    u8 pad_0x38[0x164];
    base::math::CVector3D field_0x19c;
    f32 field_0x1a8;
};

struct UnkRepositionOutput_l9904c8 {
    u8 pad_0x0[0x10];
    f32 field_0x10;
    u8 pad_0x14[0xc];
    f32 field_0x20;
    u8 pad_0x24[0xc];
    f32 field_0x30;
    u8 pad_0x34[0x2c];
    base::math::CVector3D field_0x60;
    base::math::CVector3D field_0x6c;

    base::math::CVector3D Position() const {
        return base::math::CVector3D{field_0x10, field_0x20, field_0x30};
    }
};
static_assert(__builtin_offsetof(UnkRepositionActor_l9904c8, field_0x220) == 0x220, "");
static_assert(__builtin_offsetof(UnkRepositionState_l9904c8, field_0x19c) == 0x19c, "");
static_assert(__builtin_offsetof(UnkRepositionOutput_l9904c8, field_0x60) == 0x60, "");

static inline base::math::CVector3D Direction(const base::math::Matrix44& m) {
    return base::math::CVector3D{m.m[2], m.m[6], m.m[10]};
}

void fn_71009904c8(UnkRepositionState_l9904c8* self, UnkRepositionOutput_l9904c8* out) {
    if (self->field_0x1a8 == 0.0f)
        return;
    UnkAnimationComponent* animation = self->field_0x30->field_0x220;
    if (animation && fn_710117b348(animation, CCharClassProcessCrouchRepositionTrack::refl_GetClass())) {
        UnkTrackQuery query = {CCharClassProcessCrouchRepositionTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(self->field_0x30->field_0x220, &query);
        f32 length = query.result->end - query.result->start;
        f32 t = fn_7101177ea0(self->field_0x30->field_0x220, 0xf4061ff25a2163d6) - query.result->start;
        f32 value = 0.0f;
        if (!(t <= 0.0f))
            value = t >= length ? length : t;
        f32 ratio = value / length;
        base::math::CVector3D offset =
            Direction(fn_710002614c(&self->field_0x30->field_0x38)) * self->field_0x1a8;
        base::math::CVector3D scaled{ratio * offset.x, ratio * offset.y, ratio * offset.z};
        base::math::CVector3D delta = self->field_0x19c + scaled - out->Position();
        out->field_0x60 = delta;
        out->field_0x6c = delta;
        return;
    }
    base::math::CVector3D offset =
        Direction(fn_710002614c(&self->field_0x30->field_0x38)) * self->field_0x1a8;
    base::math::CVector3D delta = self->field_0x19c + offset - out->Position();
    out->field_0x60 = delta;
    out->field_0x6c = delta;
    self->field_0x1a8 = 0.0f;
}
