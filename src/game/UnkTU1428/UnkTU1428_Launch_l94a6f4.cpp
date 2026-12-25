// CMorphBallMovement's unit: a jump of the ball. Slow motion scales the jump's speed; off the ground it
// is refused while the timer at +0x200 is over its limit. Rolling freely the ball jumps straight up, or
// along the surface it holds on to; on a contact it jumps away from it, weaker to the sides and downwards.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/reflection/UnkClassGetters.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2689.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkMorphBall_aab8;
struct UnkMorphBallDamp;
struct UnkBallMovement_l94ac7c;
struct UnkInputComponent_l872690;
struct UnkInputValueList_l872690;

void fn_710094ac7c(UnkBallMovement_l94ac7c* self);
Vector3 fn_710094aab8(UnkMorphBall_aab8* self, Vector3 dir);
void fn_7100872690(UnkInputComponent_l872690* self, f32 dt, void* arg, const UnkInputValueList_l872690* values,
                   bool a, bool b, bool reset, bool clear);

__attribute__((visibility("hidden"))) extern char g_unk_71727394b8[];

struct UnkBallActor_l94a6f4 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent_l872690* input;  // 0x1d8
};

struct UnkBallContact_l94a6f4 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkBallJump_l94a6f4 {
    u8 pad_0x0[0x30];
    UnkBallActor_l94a6f4* actor;  // 0x30
    u8 pad_0x38[0x128 - 0x38];
    UnkBallContact_l94a6f4* contact;  // 0x128
    u8 pad_0x130[0x148 - 0x130];
    Vector3 contact_dir;  // 0x148
    Vector3 surface_dir;  // 0x154
    u8 pad_0x160[0x1d8 - 0x160];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x200 - 0x1e4];
    f32 air_time;  // 0x200
    u8 pad_0x204[0x3a8 - 0x204];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x2288 - 0x3a9];
    u32 state;  // 0x2288
    u8 pad_0x228c[0x229c - 0x228c];
    f32 jump_speed;  // 0x229c
    u8 pad_0x22a0[0x22ac - 0x22a0];
    f32 max_air_time;  // 0x22ac
    u8 pad_0x22b0[0x23d4 - 0x22b0];
    bool field_0x23d4;
    bool field_0x23d5;
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    u8 pad_0x23d9[0x23e0 - 0x23d9];
    u8 input_values[8];  // 0x23e0
    u8 pad_0x23e8[0x2520 - 0x23e8];
    f32 field_0x2520;
    u8 pad_0x2524[0x252c - 0x2524];
    bool field_0x252c;
    u8 pad_0x252d[0x2538 - 0x252d];
    bool rolling;  // 0x2538
};
static_assert(__builtin_offsetof(UnkBallJump_l94a6f4, max_air_time) == 0x22ac, "layout");
static_assert(__builtin_offsetof(UnkBallJump_l94a6f4, rolling) == 0x2538, "layout");

// CPlayerMovement's tunable.
struct UnkJumpTunable_l94a6f4 {
    u8 pad_0x0[0x2c];
    f32 slow_jump_scale;  // 0x2c
};

static inline f32 SlowJumpScale() {
    return reinterpret_cast<const UnkJumpTunable_l94a6f4&>(g_tunable_player_movement).slow_jump_scale;
}

static inline bool IsSlowMotion() {
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    return (manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled && !slomo->paused;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline bool IsNear(const Vector3& a, const Vector3& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y) && IsNear(a.z, b.z);
}

void fn_710094a6f4(UnkBallJump_l94a6f4* self) {
    f32 speed = self->jump_speed;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    if ((manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled) {
        bool paused = slomo->paused;
        f32 scaled = speed * SlowJumpScale();
        speed = paused ? speed : scaled;
    }
    if (!self->grounded && !(self->air_time <= self->max_air_time))
        return;
    self->air_time = self->max_air_time + 1.1920929e-7f;

    if (self->state == 1) {
        self->velocity.y = speed;
        if (fn_71009438e8(reinterpret_cast<UnkMorphBallDamp*>(self))) {
            Vector3 dir = fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), self->surface_dir);
            self->velocity = dir * speed;
        }
    } else if (self->contact && self->contact->object) {
        Vector3 contact_dir = self->contact_dir;
        Vector3 surface_dir = self->surface_dir;
        Vector3 away = -contact_dir;
        Vector3 dir = fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), away);
        if (self->state == 1) {
            if (self->rolling)
                self->rolling = false;
        } else {
            fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 0);
        }
        self->rolling = false;

        f32 rise = 1.0f;
        if (dir.y > 0.7f) {
            if (IsNear(away, surface_dir) || contact_dir.y < -0.9f) {
                dir.x = 0.0f;
                dir.y = 1.0f;
            }
        } else if (dir.y < 0.0f) {
            rise = 0.5f;
        }
        dir.x *= 0.5f;
        dir.y *= rise;
        self->velocity = dir * speed;

        self->field_0x2520 = IsSlowMotion() ? 0.04f : 0.01f;
        self->field_0x252c = true;
        self->field_0x23d6 = false;
        self->field_0x23d7 = true;
        self->field_0x23d8 = true;
        if (dir.y < 0.95f)
            fn_7100872690(self->actor->input, 0.2f, g_unk_71727394b8,
                          reinterpret_cast<const UnkInputValueList_l872690*>(self->input_values), true, true, false,
                          false);
        self->field_0x23d4 = true;
        self->field_0x23d5 = true;
        self->field_0x23d7 = true;
    }
    fn_710094ac7c(reinterpret_cast<UnkBallMovement_l94ac7c*>(self));
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Dots within this of zero snap to zero.
static inline f32 SnapNearAxis(f32 d) {
    return (d < 0.995f && d > -0.995f) ? 0.0f : d;
}

// The nearest of the four axes to a direction, with the direction's sign along it. fn_710094a6f4 needs the
// definition here: its last call is a tail call only when the compiler sees that this keeps no pointer.
Vector3 fn_710094aab8(UnkMorphBall_aab8* self, Vector3 dir) {
    const f32 kDiagonal = 0x1.6a0358p-1f;  // about 1/sqrt(2)
    const Vector3 up(0.0f, 1.0f, 0.0f);
    const Vector3 right(1.0f, 0.0f, 0.0f);
    const Vector3 diagonal(kDiagonal, kDiagonal, 0.0f);
    const Vector3 antidiagonal(-kDiagonal, kDiagonal, 0.0f);

    f32 dot_up = SnapNearAxis(Dot(dir, up));
    f32 dot_right = SnapNearAxis(Dot(dir, right));
    f32 dot_diagonal = Dot(dir, diagonal);
    f32 dot_antidiagonal = Dot(dir, antidiagonal);

    f32 abs_up = __builtin_fabsf(dot_up);
    f32 abs_right = __builtin_fabsf(dot_right);
    f32 abs_diagonal = __builtin_fabsf(dot_diagonal);
    f32 abs_antidiagonal = __builtin_fabsf(dot_antidiagonal);

    f32 best = abs_up < abs_right ? abs_right : abs_up;
    best = best < abs_diagonal ? abs_diagonal : best;
    best = best < abs_antidiagonal ? abs_antidiagonal : best;

    Vector3 axis;
    f32 z;
    if (abs_up == best) {
        f32 sign = Sign(dot_up);
        axis.x = up.x * sign;
        axis.y = up.y * sign;
        z = up.z * sign;
    } else if (abs_right == best) {
        f32 sign = Sign(dot_right);
        axis.x = right.x * sign;
        axis.y = right.y * sign;
        z = right.z * sign;
    } else if (abs_diagonal == best) {
        f32 sign = Sign(dot_diagonal);
        axis.x = diagonal.x * sign;
        axis.y = diagonal.y * sign;
        z = diagonal.z * sign;
    } else if (!(abs_antidiagonal == best)) {
        // A direction that is not a number.
        axis = up;
        return axis;
    } else {
        f32 sign = Sign(dot_antidiagonal);
        axis.x = antidiagonal.x * sign;
        axis.y = antidiagonal.y * sign;
        axis.z = antidiagonal.z * sign;
        return axis;
    }
    axis.z = z;
    return axis;
}
