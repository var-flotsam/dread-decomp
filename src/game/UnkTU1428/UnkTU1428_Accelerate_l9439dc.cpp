// UnkTU1428 (CMorphBallMovement's unit): the ball's speed along a direction for one step: the boost
// wears off, the input accelerates or brakes it, and the result is held to the mode's top speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CMovementComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkPlayer;

// The speed booster's tunable (g_tunable_ability_speed_booster), as far as read here.
struct base::reflection::UnkTunable {
    u8 pad_0x0[0x34];
    f32 field_0x34;
};

// The speed from which the loop's pitch drops, in the morph ball tunables (g_tunable_morph_ball_movement).
struct UnkBallTunable_l9459b8 {
    u8 pad_0x0[0x58];
    f32 pitch_speed;  // +0x58
};
extern UnkBallTunable_l9459b8 g_tunable_morph_ball_movement;

struct UnkMorphBallTunable_l9439dc {
    u8 pad_0x0[0x5c];
    f32 field_0x5c;
};

// A boost: how much speed it still adds, and the way it goes.
struct UnkBoost_l9439dc {
    f32 speed;
    Vector3 dir;

    void Clear() {
        speed = 0.0f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
};

struct UnkRollConfig_l9439dc {
    u8 pad_0x0[0xc8];
    f32 boost_decay;  // 0xc8
    u8 pad_0xcc[4];
    f32 brake;  // 0xd0
    f32 accel;  // 0xd4
};

struct UnkRollContact_l9439dc {
    u8 pad_0x0[0x10];
    void* collider;  // 0x10
};

inline bool IsNearZero_l9439dc(f32 v, f32 epsilon) {
    return v - epsilon <= 0.0f && v + epsilon >= 0.0f;
}

struct UnkRollMovement_l9439dc {
    void** vtable;
    u8 pad_0x8[0x40 - 0x8];
    Vector3 input;  // 0x40
    u8 pad_0x4c[0x7c - 0x4c];
    f32 field_0x7c;
    u8 pad_0x80[0xf9 - 0x80];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkRollContact_l9439dc* contact;  // 0x128
    u8 pad_0x130[0x1d8 - 0x130];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x3a8 - 0x1e4];
    bool field_0x3a8;
    u8 pad_0x3a9[3];
    f32 field_0x3ac;
    u8 pad_0x3b0[0x7e4 - 0x3b0];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2280 - 0x7e5];
    UnkRollConfig_l9439dc* config;  // 0x2280
    s32 mode;                       // 0x2288
    f32 fRunningSpeedX;                // 0x228c
    f32 fSpiderRunningSpeedX;                // 0x2290
    f32 fSpiderImpulseSpeedX;                // 0x2294
    f32 fAirRunningSpeedX;
    u8 pad_0x229c[0x2540 - 0x229c];
    bool field_0x2540;
    u8 pad_0x2541[3];
    f32 mode_time;  // 0x2544
    u8 pad_0x2548[0x2634 - 0x2548];
    UnkBoost_l9439dc boost;  // 0x2634
    u8 pad_0x2644[0x2658 - 0x2644];
    f32 field_0x2658;

    bool vf_0x3b0() { return reinterpret_cast<bool (*)(UnkRollMovement_l9439dc*)>(vtable[0x3b0 / 8])(this); }
    bool HoldsSurface() const { return mode == 2 || mode == 4 || mode == 5; }
    f32 ModeLimit() const {
        switch (mode) {
        case 1:
            return fRunningSpeedX;
        case 2:
        case 4:
        case 5:
            return fSpiderRunningSpeedX;
        case 3:
            return fSpiderImpulseSpeedX;
        default:
            return 0.0f;
        }
    }
    // Whether the speed is held to fAirRunningSpeedX when the speed booster isn't on.
    bool UsesOtherLimit() const {
        if (airborne || !contact || !contact->collider)
            return true;
        if (field_0x3a8)
            return false;
        if (field_0x3ac != 0.0f)
            return true;
        return IsNearZero_l9439dc(input.x, 0.001f) && IsNearZero_l9439dc(input.y, 0.001f) &&
               input.z - 0.001f <= 0.0f && input.z + 0.001f >= 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkRollMovement_l9439dc, boost) == 0x2634, "layout");
static_assert(__builtin_offsetof(UnkRollMovement_l9439dc, field_0x2658) == 0x2658, "layout");

inline bool SpeedBoosted_l9439dc() {
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    return ability && fn_710033cf20(ability);
}

inline bool IsSlowMotion_l9439dc(UnkGameManager* manager) {
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        return slomo->enabled && !slomo->paused;
    }
    return false;
}

// The speed limit for the mode, as fn_71009403c4 gives it.
inline f32 SpeedLimit_l9439dc(UnkRollMovement_l9439dc* self) {
    f32 limit = self->ModeLimit();
    if (IsSlowMotion_l9439dc(g_unk_7101d47310))
        limit *= fn_71010d6858();
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710033cf20(ability))
        limit *= g_tunable_ability_speed_booster.field_0x34;
    return limit;
}

inline f32 ScaledIf_l9439dc(bool scaled, f32 speed, const f32& scale) {
    return scaled ? speed * scale : speed;
}

inline f32 Sign_l9439dc(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

// Braking: with the input against the speed, the speed left is a part of it, the input's way.
inline bool Brake_l9439dc(UnkRollMovement_l9439dc* self, f32 speed, f32 brake, f32& left) {
    const f32 grip = self->airborne ? brake : 0.0f;
    const f32 input = self->input.x;
    if (speed < 0.0f && input > 0.0f) {
        left = __builtin_fabsf(speed * grip);
        return true;
    }
    if (speed > 0.0f && input < 0.0f) {
        left = -__builtin_fabsf(speed * grip);
        return true;
    }
    return false;
}

void fn_71009439dc(UnkRollMovement_l9439dc* self, const Vector3* dir, f32 dt) {
    if (self->boost.speed > 0.0f) {
        self->boost.speed -= self->config->boost_decay * dt;
        if (self->boost.speed < 0.0f || Dot(self->velocity, self->boost.dir) < 0.001f)
            self->boost.Clear();
    }

    if (!(self->field_0x7c > 0.0f) && !(self->HoldsSurface() && self->mode_time > 0.0f && !self->field_0x2540) &&
        !(fn_71010d15ac(reinterpret_cast<UnkGroundMovement_ovb0138*>(self)) && self->vf_0x3b0()))
        return;

    const f32 brake = self->config->brake;
    const f32 accel = self->config->accel;
    const f32 speed = Dot(*dir, self->velocity);
    const bool boosted = SpeedBoosted_l9439dc();
    f32 target = boosted ? speed / g_tunable_ability_speed_booster.field_0x34 : speed;
    if (self->mode == 3) {
        target = self->fSpiderImpulseSpeedX;
    } else if (!(self->HoldsSurface() && self->mode_time > 0.0f)) {
        if (self->field_0x2658 == 0.0f && Brake_l9439dc(self, speed, brake, target))
            self->boost.Clear();
        target = target + accel * self->input.x * dt;
    } else {
        Brake_l9439dc(self, speed, brake, target);
        target = accel * self->input.x * dt + target;
    }
    if (boosted)
        target *= g_tunable_ability_speed_booster.field_0x34;

    f32 limit = SpeedLimit_l9439dc(self);
    if (self->mode == 3) {
        limit = self->fSpiderImpulseSpeedX;
        if (boosted)
            limit *= g_tunable_ability_speed_booster.field_0x34;
    } else if (!boosted) {
        if (self->UsesOtherLimit())
            limit = self->fAirRunningSpeedX;
    }
    limit = ScaledIf_l9439dc(
        self->field_0x7e4, limit,
        reinterpret_cast<const UnkMorphBallTunable_l9439dc&>(g_tunable_morph_ball_movement).field_0x5c);

    f32 next;
    if (self->field_0x2658 > 0.0f && !IsNearZero_l9439dc(speed, 0.1f) &&
        Sign_l9439dc(target) == Sign_l9439dc(speed) && __builtin_fabsf(target) >= __builtin_fabsf(speed))
        next = speed;
    else
        next = target <= -limit ? -limit : target >= limit ? limit : target;

    const Vector3 step = *dir * (next + self->boost.speed * Sign_l9439dc(next) - speed);
    self->velocity.x += step.x;
    self->velocity.y += step.y;
    self->velocity.z += step.z;
}
