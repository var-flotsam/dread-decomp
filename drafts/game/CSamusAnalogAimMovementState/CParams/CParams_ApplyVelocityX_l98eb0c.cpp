// In the CSamusAnalogAimMovementState::CParams unit: fn_710098eb0c sets the movement's horizontal velocity
// from the input while aiming, capping a turn-around at the top speed. Names and layouts are placeholders.
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "base/math/Vector3.h"
#include "game/UnkMovementVec_71010d08d4.h"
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

void fn_710098eb0c(UnkAimParams_l98eb0c* self) {
    if (self->movement->vf_0x3b0()) {
        UnkTrackQuery query = {CCharClassIgnoreAirMovementTrack::refl_GetClass(), nullptr, -1.0f};
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation == nullptr || !fn_710117b08c(animation, &query))
            return;
        if (!static_cast<CCharClassIgnoreAirMovementTrack*>(query.result)->bResetPhysicsVelocityX)
            return;
        UnkAimMovement_l98eb0c* movement = self->movement;
        UnkMovementVec_71010d08d4 velocity = {0.0f, movement->velocity.y, movement->velocity.z};
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &velocity, true);
        return;
    }

    UnkAimMovement_l98eb0c* movement = self->movement;
    base::math::Vector3 velocity = movement->velocity;
    f32 groundInput = movement->field_0x40;
    f32 airInput = movement->field_0x58;
    f32 inputScale = movement->field_0x7c;
    f32 maxSpeed = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(movement));

    f32 target;
    if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement)))
        target = airInput * maxSpeed;
    else if (inputScale > 0.0f)
        target = groundInput * maxSpeed;
    else
        target = 0.0f;

    f32 current = velocity.x;
    movement = self->movement;
    bool allowed = true;
    if (movement->field_0x2334 > 0.0f)
        allowed = target * movement->field_0x2330 <= 0.0f;
    bool turning = (current <= 0.0f && target > 0.0f) || (target < 0.0f && current >= 0.0f);
    bool change = turning | fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement)) ||
                  __builtin_fabsf(current) < __builtin_fabsf(target);
    if (!(allowed & change))
        return;

    if ((target > 0.0f && current < 0.0f) || (target < 0.0f && current > 0.0f)) {
        f32 speed = __builtin_fabsf(current);
        speed = speed < maxSpeed ? speed : maxSpeed;
        velocity.x = target > 0.0f ? speed : -speed;
    } else {
        velocity.x = target;
    }
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(self->movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
}
