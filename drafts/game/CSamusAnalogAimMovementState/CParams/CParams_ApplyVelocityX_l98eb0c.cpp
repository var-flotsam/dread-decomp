// In the CSamusAnalogAimMovementState::CParams unit: fn_710098eb0c sets the movement's horizontal velocity
// from the input while aiming, capping a turn-around at the top speed. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassIgnoreAirMovementTrack.h"
#include "types.h"

struct UnkAimMovement_l98eb0c {
    virtual void vf_0x0();
    u8 pad_0x8[0x38];
    f32 field_0x40;
    u8 pad_0x44[0x14];
    f32 field_0x58;
    u8 pad_0x5c[0x20];
    f32 field_0x7c;
    u8 pad_0x80[0x158];
    base::math::Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x214c];
    f32 field_0x2330;
    f32 field_0x2334;

    bool vf_0x3b0() {
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<bool (*)(UnkAimMovement_l98eb0c*)>(vtable[0x3b0 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkAimMovement_l98eb0c, velocity) == 0x1d8, "UnkAimMovement_l98eb0c layout");
static_assert(__builtin_offsetof(UnkAimMovement_l98eb0c, field_0x2330) == 0x2330, "UnkAimMovement_l98eb0c layout");

struct UnkAimOwner_l98eb0c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkAimParams_l98eb0c {
    u8 pad_0x0[0x30];
    UnkAimOwner_l98eb0c* owner;
    UnkAimMovement_l98eb0c* movement;  // 0x38
};

static inline void SetVelocity(UnkAimMovement_l98eb0c* movement, const base::math::Vector3& velocity) {
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
}

static inline f32 TargetSpeed(UnkAimParams_l98eb0c* self, f32 groundInput, f32 airInput, f32 inputScale,
                              f32 maxSpeed) {
    if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement)))
        return airInput * maxSpeed;
    if (inputScale > 0.0f)
        return groundInput * maxSpeed;
    return 0.0f;
}

void fn_710098eb0c(UnkAimParams_l98eb0c* self) {
    if (self->movement->vf_0x3b0()) {
        UnkTrackQuery query = {CCharClassIgnoreAirMovementTrack::refl_GetClass(), nullptr, -1.0f};
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation && fn_710117b08c(animation, &query) &&
            static_cast<CCharClassIgnoreAirMovementTrack*>(query.result)->bResetPhysicsVelocityX) {
            base::math::Vector3 velocity = self->movement->velocity;
            velocity.x = 0.0f;
            SetVelocity(self->movement, velocity);
        }
        return;
    }

    UnkAimMovement_l98eb0c* movement = self->movement;
    base::math::Vector3 velocity = movement->velocity;
    f32 groundInput = movement->field_0x40;
    f32 airInput = movement->field_0x58;
    f32 inputScale = movement->field_0x7c;
    f32 maxSpeed = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(movement));
    f32 target = TargetSpeed(self, groundInput, airInput, inputScale, maxSpeed);

    f32 current = velocity.x;
    movement = self->movement;
    bool allowed = true;
    if (movement->field_0x2334 > 0.0f)
        allowed = !(target * movement->field_0x2330 > 0.0f);
    bool turning = (current <= 0.0f && target > 0.0f) || (target < 0.0f && current >= 0.0f);
    bool stronger = fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement)) ||
                    __builtin_fabsf(current) < __builtin_fabsf(target);
    if (allowed & (turning | stronger)) {
        if ((target > 0.0f && current < 0.0f) || (target < 0.0f && current > 0.0f)) {
            f32 speed = __builtin_fabsf(current);
            speed = speed < maxSpeed ? speed : maxSpeed;
            velocity.x = target > 0.0f ? speed : -speed;
        } else {
            velocity.x = target;
        }
        SetVelocity(self->movement, velocity);
    }
}
