// Unit 1119: steers the object toward its field_0xd4 point as seen from `pos`: works out the acceleration (or
// the braking) its overrides ask for, bends it round the current path entry, steps the velocity with it and
// puts the point to move to at +0x38.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU1118.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;
struct UnkAimOwner_b0197;
struct UnkUnit1118Object_b69a4;
struct UnkEntryList_b69a4;

bool fn_7100700594(UnkAimOwner_b0197* self, f32 threshold);
UnkEntryList_b69a4* fn_71006fe07c(UnkUnit1118Object_b69a4* self, UnkEntryList_b69a4* from, s32 index);
struct UnkSelf_l700734;
void fn_7100700734(UnkSelf_l700734* self, const CVector2D* pos, u32 mask, f32 scale, f32 strength);

// An entry of a path: slot 3 gives its position.
struct UnkPathEntry_l6ffce4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();
};

struct UnkOwnerCollider_l6ffce4 {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

struct UnkOwnerActor_l6ffce4 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkOwnerCollider_l6ffce4* collider;  // 0x218
};

// The object as this function reads it (UnkTU1119_l6ff9c4).
struct UnkMover_l6ffce4 {
    u8 pad_0x0[0x30];
    UnkOwnerActor_l6ffce4* owner;  // 0x30
    CVector3D goal;                // 0x38
    u8 pad_0x44[0xc];
    f32 speed;  // 0x50
    u8 pad_0x54[0x5c];
    s32 entry_index;  // 0xb0
    u8 pad_0xb4[0x14];
    bool field_0xc8;
    u8 pad_0xc9[0xb];
    CVector2D point;  // 0xd4
    u8 pad_0xdc[0x8];
    CVector2D field_0xe4;
    u8 pad_0xec[0x12c9c - 0xec];
    bool item_ready;  // 0x12c9c
    u8 pad_0x12c9d[0x23];
    f32 max_speed;  // 0x12cc0
    bool has_max_speed;
    u8 pad_0x12cc5[0x3f];
    f32 acceleration;  // 0x12d04
    bool has_acceleration;
    u8 pad_0x12d09[0xa7];
    f32 turn_factor;  // 0x12db0
    bool has_turn_factor;
    u8 pad_0x12db5[0x3];
    f32 turn_threshold;  // 0x12db8
    bool has_turn_threshold;
    u8 turn_steers;  // 0x12dbd
    bool has_turn_steers;
    u8 pad_0x12dbf[0x2];
    u8 collides;  // 0x12dc1
    bool has_collides;
    u8 pad_0x12dc3[0x1];
    f32 collide_dist_sq;  // 0x12dc4
    bool has_collide_dist_sq;
    u8 pad_0x12dc9[0x3];
    f32 collide_factor;  // 0x12dcc
    bool has_collide_factor;
    u8 avoids;  // 0x12dd1
    bool has_avoids;
    u8 pad_0x12dd3[0x1];
    u32 avoid_mask;  // 0x12dd4
    bool has_avoid_mask;
    u8 pad_0x12dd9[0x3];
    f32 avoid_factor;  // 0x12ddc
    bool has_avoid_factor;
    u8 slows_near;  // 0x12de1
    bool has_slows_near;
    u8 slows_waiting;  // 0x12de3
    bool has_slows_waiting;
    u8 pad_0x12de5[0x3];
    f32 slow_factor;  // 0x12de8
    bool has_slow_factor;
    u8 pad_0x12ded[0x3];
    f32 slow_dist_sq;  // 0x12df0
    bool has_slow_dist_sq;
    u8 holds;  // 0x12df5
    bool has_holds;
    u8 circles;  // 0x12df7
    bool has_circles;
    u8 pad_0x12df9[0x3];
    f32 circle_acceleration;  // 0x12dfc
    bool has_circle_acceleration;
    u8 pad_0x12e01[0x3];
    f32 circle_speed;  // 0x12e04
    bool has_circle_speed;
    u8 pad_0x12e09[0xb];
    f32 reach;  // 0x12e14
    bool has_reach;
    u8 pad_0x12e19[0x7];
    f32 velocity_x;  // 0x12e20
    f32 velocity_y;
    f32 desired_x;  // 0x12e28
    f32 desired_y;
};
static_assert(__builtin_offsetof(UnkMover_l6ffce4, field_0xe4) == 0xe4, "layout");
static_assert(__builtin_offsetof(UnkMover_l6ffce4, max_speed) == 0x12cc0, "layout");
static_assert(__builtin_offsetof(UnkMover_l6ffce4, turn_steers) == 0x12dbd, "layout");
static_assert(__builtin_offsetof(UnkMover_l6ffce4, velocity_x) == 0x12e20, "layout");

// Takes the value of an override that is set.
static inline void Override(bool has, const f32& value, f32& out) {
    if (has)
        out = value;
}

// How fast the object may go and how hard it may speed up.
struct UnkLimits_l6ffce4 {
    f32 speed;
    f32 acceleration;
};

static inline f32 LengthSq(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 Length(f32 x, f32 y) {
    return sqrtf(LengthSq(x, y));
}

static inline CVector2D Vec2(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

static inline void Normalize(f32& x, f32& y) {
    f32 length = Length(x, y);
    if (length != 0.0f) {
        x /= length;
        y /= length;
    }
}

static inline bool IsNearZero(f32 v, f32 epsilon) {
    return v - epsilon <= 0.0f && v + epsilon >= 0.0f;
}

// The change that brings the velocity to the desired one in one step.
static inline CVector2D ToDesired(const UnkMover_l6ffce4* self, f32 dt) {
    if (dt > 0.0f) {
        f32 x = self->desired_x - self->velocity_x;
        f32 y = self->desired_y - self->velocity_y;
        f32 inverse = 1.0f / dt;
        return Vec2(inverse * x, inverse * y);
    }
    return Vec2(0.0f, 0.0f);
}

void fn_71006ffce4(UnkMover_l6ffce4* self, f32 dt, CVector2D* pos) {
    CVector2D dir = Vec2(self->point.x - pos->x, self->point.y - pos->y);
    f32 dist_sq = LengthSq(dir.x, dir.y);
    f32 dist = sqrtf(dist_sq);
    if (dist != 0.0f)
        dir = Vec2(dir.x / dist, dir.y / dist);

    UnkLimits_l6ffce4 limits;
    limits.speed = 0.0f;
    Override(self->has_max_speed, self->max_speed, limits.speed);
    const f32 max_speed = limits.speed;
    self->desired_x = dir.x * max_speed;
    self->desired_y = dir.y * max_speed;
    limits.acceleration = 0.0f;
    Override(self->has_acceleration, self->acceleration, limits.acceleration);
    f32 acceleration = limits.acceleration;
    f32 turn_factor = (self->has_turn_factor ? self->turn_factor : 1.0f);
    f32 turn_threshold = (self->has_turn_threshold ? self->turn_threshold : 0.0f);
    u8 turn_steers = (self->has_turn_steers ? self->turn_steers : 0);

    CVector2D change;
    if (fn_7100700594(reinterpret_cast<UnkAimOwner_b0197*>(self), turn_threshold)) {
        // Turning: steers on or brakes.
        acceleration *= turn_factor;
        limits.acceleration = acceleration;
        if (turn_steers) {
            change = ToDesired(self, dt);
        } else {
            CVector2D brake = Vec2(-self->velocity_x, -self->velocity_y);
            f32 speed = Length(self->velocity_x, self->velocity_y);
            if (speed != 0.0f)
                brake = Vec2(brake.x / speed, brake.y / speed);
            change = Vec2(acceleration * brake.x, acceleration * brake.y);
        }
    } else {
        change = ToDesired(self, dt);
        u8 slows_near = (self->has_slows_near ? self->slows_near : 0);
        u8 slows_waiting = (self->has_slows_waiting ? self->slows_waiting : 0);
        if (slows_near) {
            const f32 along = dir.x * self->velocity_x + dir.y * self->velocity_y;
            f32 slow_dist_sq = 0.0f;
            Override(self->has_slow_dist_sq, self->slow_dist_sq, slow_dist_sq);
            if (along < 0.95f && dist_sq < slow_dist_sq) {
                acceleration *= (self->has_slow_factor ? self->slow_factor : 0.0f);
                limits.acceleration = acceleration;
            } else if (slows_waiting && LengthSq(self->field_0xe4.x, self->field_0xe4.y) < slow_dist_sq) {
                limits.speed = max_speed * 0.5f;
                acceleration *= (self->has_slow_factor ? self->slow_factor : 0.0f);
                limits.acceleration = acceleration;
            }
        }

        if ((self->has_circles ? self->circles : 0)) {
            f32 circle_acceleration = (self->has_circle_acceleration ? self->circle_acceleration : 1.0f);
            f32 circle_speed = (self->has_circle_speed ? self->circle_speed : 1.0f);
            if (self->item_ready && self->entry_index != static_cast<s32>(0x80000001)) {
                CVector2D from;
                {
                    base::math::Vector3 position = self->owner->transform.GetTranslation();
                    fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
                }
                UnkPathEntry_l6ffce4* entry = reinterpret_cast<UnkPathEntry_l6ffce4*>(fn_71006fe07c(
                    reinterpret_cast<UnkUnit1118Object_b69a4*>(self),
                    reinterpret_cast<UnkEntryList_b69a4*>(fn_71006fce10(reinterpret_cast<UnkNavKind2_b66a4*>(self))),
                    self->entry_index));
                CVector2D center;
                fn_710007b430(&center, entry->vf_0x18());
                const f32 px = self->point.x;
                const f32 py = self->point.y;
                f32 dy = py - center.y;
                f32 dx = px - center.x;
                f32 cross = dy * (from.x - center.x) - dx * (from.y - center.y);
                if (!IsNearZero(cross, 0.1f)) {
                    // Pushes sideways, to the side of the entry it is already on.
                    const f32 speed = limits.speed;
                    CVector2D side;
                    if (cross > 0.0f)
                        side = Vec2(-dy, dx);
                    else if (cross < 0.0f)
                        side = Vec2(dy, -dx);
                    else
                        side = Vec2(0.0f, 0.0f);
                    limits.acceleration = acceleration * circle_acceleration;
                    limits.speed = circle_speed * speed;
                    Normalize(side.x, side.y);
                    change.x += circle_acceleration * side.x;
                    change.y += circle_acceleration * side.y;
                }
            }
        }
    }

    f32 amount = Length(change.x, change.y);
    if (amount > limits.acceleration && amount != 0.0f) {
        f32 scale = limits.acceleration / amount;
        change = Vec2(change.x * scale, change.y * scale);
    }
    const CVector2D step = Vec2(change.x * dt, change.y * dt);
    self->velocity_x += step.x;
    self->velocity_y += step.y;

    u8 collides = (self->has_collides ? self->collides : 0);
    f32 collide_dist_sq = (self->has_collide_dist_sq ? self->collide_dist_sq : 0.0f);
    if (collides && dist_sq > collide_dist_sq) {
        UnkOwnerCollider_l6ffce4* collider = self->owner->collider;
        if (collider) {
            const f32 strength = acceleration * (self->has_collide_factor ? self->collide_factor : 0.0f);
            fn_7100700734(reinterpret_cast<UnkSelf_l700734*>(self), pos, collider->mask, dt, strength);
        }
    }
    if ((self->has_avoids ? self->avoids : 0)) {
        f32 avoid_factor = (self->has_avoid_factor ? self->avoid_factor : 0.0f);
        u32 avoid_mask = (self->has_avoid_mask ? self->avoid_mask : 0);
        fn_7100700734(reinterpret_cast<UnkSelf_l700734*>(self), pos, avoid_mask, dt, acceleration * avoid_factor);
    }

    f32 speed = Length(self->velocity_x, self->velocity_y);
    self->speed = speed > limits.speed ? limits.speed : speed;
    if (Length(self->velocity_x, self->velocity_y) > limits.speed) {
        f32 length = Length(self->velocity_x, self->velocity_y);
        if (length != 0.0f) {
            self->velocity_x /= length;
            self->velocity_y /= length;
        }
        self->velocity_x *= self->speed;
        self->velocity_y *= self->speed;
    }

    // The point to move to: its own while it holds, else ahead of `pos` along the velocity.
    bool goes_ahead = self->has_holds ? !self->holds : false;
    const u8 field_0xc8 = self->field_0xc8;
    if (!goes_ahead && !field_0xc8) {
        self->goal.x = self->point.x;
        self->goal.y = self->point.y;
    } else {
        f32 reach;  // unset in the original when has_reach is false
        if (self->has_reach)
            reach = self->reach;
        f32 ahead = reach > 0.0f ? reach : 500.0f;
        CVector2D reached = Vec2(self->velocity_x * ahead, self->velocity_y * ahead);
        CVector2D goal = Vec2(pos->x + reached.x, pos->y + reached.y);
        self->goal.x = goal.x;
        self->goal.y = goal.y;
    }
    self->goal.z = 0.0f;
}
