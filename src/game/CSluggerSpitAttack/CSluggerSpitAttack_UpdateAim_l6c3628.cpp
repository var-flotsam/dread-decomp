// CSluggerSpitAttack's unit: keeps the spit aimed while the owner is busy or its AI's timer is under the attack's
// limit. Turns the aim angle by at most 15 degrees, hands it to the owner's property bag, works the spit's start and
// direction out again when nothing is held, then spits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CSluggerSpitAttack.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "types.h"

extern const base::global::CStrId g_unk_7172707bc0 __attribute__((visibility("hidden")));

struct UnkSluggerSpitAttack_l6c2290;
base::math::Vector3 fn_71006c12e8(UnkSluggerSpitAttack_l6c2290* self, const base::math::Vector3& angles);

struct UnkSluggerSpitAttack_l6c20cc;
void fn_71006c20cc(UnkSluggerSpitAttack_l6c20cc* self, const base::math::Vector3* dir, base::math::CVector3D* outDir,
                   f32* outAngle, f32* outA, f32* outB);

struct UnkSluggerBagHolder_l6c3628 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkSluggerAI_l6c3628 {
    u8 pad_0x0[0x14f8];
    f32 timer;  // 0x14f8
};

struct UnkSluggerOwner_l6c3628 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkSluggerBagHolder_l6c3628* holder;  // 0x220
};
static_assert(__builtin_offsetof(UnkSluggerOwner_l6c3628, holder) == 0x220, "layout");

struct UnkSluggerParams_l6c3628 {
    u8 pad_0x0[0x12c];
    f32 time_limit;  // 0x12c
};

struct UnkSluggerHeld_l6c3628 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkSluggerSpitAttack_l6c3628 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkSluggerParams_l6c3628* params;  // 0x28
    u8 pad_0x30[0x2c];
    base::math::Vector3 start;  // 0x5c
    u8 pad_0x68[0xc];
    base::math::CVector3D direction;  // 0x74
    bool turning;                     // 0x80
    u8 pad_0x81[7];
    UnkSluggerHeld_l6c3628* held;  // 0x88
    u8 pad_0x90[0x40];
    f32 target_angle;  // 0xd0
    f32 angle;         // 0xd4
    f32 field_0xd8;
    f32 field_0xdc;
    base::math::Vector3 field_0xe0;

    void Spit(base::math::Vector3* from, base::math::CVector3D* dir, f32 a, f32 b, base::math::Vector3* out) {
        reinterpret_cast<void (*)(UnkSluggerSpitAttack_l6c3628*, base::math::Vector3*, base::math::CVector3D*, f32, f32,
                                  base::math::Vector3*)>(vtable[0xe8 / 8])(this, from, dir, a, b, out);
    }
};
static_assert(__builtin_offsetof(UnkSluggerSpitAttack_l6c3628, field_0xe0) == 0xe0, "layout");

// `value` moved toward `target` by at most `step`.
inline f32 MoveToward(const f32& value, const f32& target, f32 step) {
    if (target > value) {
        const f32 next = value + step;
        return target < next ? target : next;
    }
    const f32 next = value - step;
    return target > next ? target : next;
}

// The owner with the members this unit reads.
inline UnkSluggerOwner_l6c3628* Body(const UnkSluggerSpitAttack_l6c3628* self) {
    return reinterpret_cast<UnkSluggerOwner_l6c3628*>(self->owner);
}

// Whether the owner's AI is still under the attack's time limit.
inline bool IsInTime(const UnkSluggerSpitAttack_l6c3628* self) {
    auto* ai = static_cast<UnkSluggerAI_l6c3628*>(self->owner->field_0x240);
    return ai && ai->timer < self->params->time_limit;
}

// Aims with the owner's angles.
inline void AimFromOwner(UnkSluggerSpitAttack_l6c3628* self) {
    base::math::Vector3 angles = Body(self)->xform.GetAngle();
    fn_71006c0e38(reinterpret_cast<UnkSluggerSpitAttack_b46a2*>(self), true, &angles);
}

void fn_71006c3628(UnkSluggerSpitAttack_l6c3628* self) {
    if (!fn_7100d7bea0(self->owner, 1) && !IsInTime(self))
        return;

    AimFromOwner(self);
    if (self->turning)
        self->angle = MoveToward(self->angle, self->target_angle, 0.2617994f);
    if (self->owner && Body(self)->holder) {
        fn_710033187c(&Body(self)->holder->bag, g_unk_7172707bc0,
                      static_cast<f32>(static_cast<f64>(self->angle * 180.0f) / 3.141592653589793));
    }

    if (!self->turning && !(self->held && self->held->target)) {
        self->start = fn_71006c12e8(reinterpret_cast<UnkSluggerSpitAttack_l6c2290*>(self),
                                    Body(self)->xform.GetAngle());
        base::math::Vector3 angles = Body(self)->xform.GetAngle();
        fn_71006c20cc(reinterpret_cast<UnkSluggerSpitAttack_l6c20cc*>(self), &angles, &self->direction,
                      &self->target_angle, &self->field_0xd8, &self->field_0xdc);
    }
    self->Spit(&self->start, &self->direction, self->field_0xd8, self->field_0xdc, &self->field_0xe0);
}
