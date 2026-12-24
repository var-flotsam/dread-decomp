// The CSamusAnalogAimMovementState::CParams unit: the horizontal steering while aiming. It picks the speed the
// input asks for and lets a turn or a faster start through unless a push goes the same way; while the movement
// is held, it only stops the player when a track asks for that. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassIgnoreAirMovementTrack.h"
#include "types.h"

using base::math::Vector3;

struct UnkAimState_l98e81c;

struct UnkAimOwner_l98eb0c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAimMovementVtable_l98eb0c;

struct UnkAimMovement_l98eb0c {
    UnkAimMovementVtable_l98eb0c* vtable;
    u8 pad_0x8[0x38];
    f32 facing;  // 0x40
    u8 pad_0x44[0x14];
    Vector3 input;  // 0x58
    u8 pad_0x64[0x18];
    f32 input_length;  // 0x7c
    u8 pad_0x80[0x158];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x214c];
    f32 push_side;  // 0x2330
    f32 push_time;  // 0x2334

    // A push is on, and `speed` goes the same way.
    bool PushedAlong(f32 speed) const { return push_time > 0.0f && speed * push_side > 0.0f; }
};
static_assert(__builtin_offsetof(UnkAimMovement_l98eb0c, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkAimMovement_l98eb0c, push_time) == 0x2334, "layout");

struct UnkAimMovementVtable_l98eb0c {
    void* pad_0x0[0x3b0 / 8];
    bool (*vf_0x3b0)(UnkAimMovement_l98eb0c* self);
};

struct UnkAimParams_l98eb0c {
    u8 pad_0x0[0x30];
    UnkAimOwner_l98eb0c* owner;        // 0x30
    UnkAimMovement_l98eb0c* movement;  // 0x38
};

static inline bool IsFree(UnkAimMovement_l98eb0c* movement) {
    return fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement));
}

static inline void SetVelocity(UnkAimMovement_l98eb0c* movement, const Vector3& velocity) {
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
}

inline bool GoesRight(f32 speed) {
    return speed > 0.0f;
}

inline bool GoesLeft(f32 speed) {
    return speed < 0.0f;
}

inline f32 Min(const f32& a, const f32& b) {
    return b < a ? b : a;
}

// Puts the horizontal speed on `target`; a turn starts from the speed it had, up to `max_speed`.
static inline void Steer(UnkAimParams_l98eb0c* self, f32 facing, f32 input, f32 input_length, const Vector3& start) {
    Vector3 velocity = start;
    f32 speed = velocity.x;
    f32 max_speed = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(self->movement));

    f32 target = 0.0f;
    if (IsFree(self->movement))
        target = input * max_speed;
    else if (input_length > 0.0f)
        target = facing * max_speed;

    bool allowed = !self->movement->PushedAlong(target);
    bool turning = (speed <= 0.0f && target > 0.0f) || (target < 0.0f && velocity.x >= 0.0f);
    bool faster = IsFree(self->movement) || fabsf(velocity.x) < fabsf(target);
    if (allowed && (turning || faster)) {
        if ((GoesRight(target) && GoesLeft(velocity.x)) || (GoesLeft(target) && GoesRight(velocity.x))) {
            if (GoesRight(target))
                velocity.x = Min(max_speed, fabsf(velocity.x));
            else
                velocity.x = -Min(max_speed, fabsf(velocity.x));
        } else {
            velocity.x = target;
        }
        SetVelocity(self->movement, velocity);
    }
}

void fn_710098eb0c(UnkAimState_l98e81c* state) {
    UnkAimParams_l98eb0c* self = reinterpret_cast<UnkAimParams_l98eb0c*>(state);
    if (self->movement->vtable->vf_0x3b0(self->movement)) {
        UnkTrackQuery query = {CCharClassIgnoreAirMovementTrack::refl_GetClass(), nullptr, -1.0f};
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation && fn_710117b08c(animation, &query) &&
            static_cast<CCharClassIgnoreAirMovementTrack*>(query.result)->bResetPhysicsVelocityX) {
            Vector3 velocity = self->movement->velocity;
            velocity.x = 0.0f;
            SetVelocity(self->movement, velocity);
        }
        return;
    }

    Steer(self, self->movement->facing, self->movement->input.x, self->movement->input_length,
          self->movement->velocity);
}
