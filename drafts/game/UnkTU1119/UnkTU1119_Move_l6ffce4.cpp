// Unit 1119: steers the object toward its field_0xd4 point as seen from `pos`: works out the acceleration (or
// the braking) its overrides ask for, bends it round the current path entry, steps the velocity with it and
// puts the point to move to at +0x38.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU1118.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;
struct UnkAimOwner_b0197;
struct UnkUnit1118Object_b69a4;
struct UnkEntryList_b69a4;

bool fn_7100700594(UnkAimOwner_b0197* self, f32 threshold);
UnkEntryList_b69a4* fn_71006fe07c(UnkUnit1118Object_b69a4* self, UnkEntryList_b69a4* from, s32 index);
void fn_7100700734(UnkTU1119_l6ff9c4* self, f32 dt, CVector2D* pos, f32 strength, u32 mask);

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
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b0];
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

// How fast the object may go and how hard it may speed up.
struct UnkLimits_l6ffce4 {
    f32 speed;
    f32 acceleration;
};

static inline void CopyLimits(UnkLimits_l6ffce4& to, const UnkLimits_l6ffce4& from) {
    to = from;
}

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
    limits.speed = (self->has_max_speed ? self->max_speed : 0.0f);
    self->desired_x = dir.x * limits.speed;
    self->desired_y = dir.y * limits.speed;
    limits.acceleration = (self->has_acceleration ? self->acceleration : 0.0f);
    f32 turn_factor = (self->has_turn_factor ? self->turn_factor : 1.0f);
    f32 turn_threshold = (self->has_turn_threshold ? self->turn_threshold : 0.0f);
    u8 turn_steers = (self->has_turn_steers ? self->turn_steers : 0);

    UnkLimits_l6ffce4 applied;
    CVector2D change;
    if (fn_7100700594(reinterpret_cast<UnkAimOwner_b0197*>(self), turn_threshold)) {
        // Turning: steers on or brakes.
        limits.acceleration *= turn_factor;
        CopyLimits(applied, limits);
        if (turn_steers) {
            change = ToDesired(self, dt);
        } else {
            CVector2D brake = Vec2(-self->velocity_x, -self->velocity_y);
            f32 speed = Length(self->velocity_x, self->velocity_y);
            if (speed != 0.0f)
                brake = Vec2(brake.x / speed, brake.y / speed);
            change = Vec2(limits.acceleration * brake.x, limits.acceleration * brake.y);
        }
    } else {
        change = ToDesired(self, dt);
        u8 slows_near = (self->has_slows_near ? self->slows_near : 0);
        u8 slows_waiting = (self->has_slows_waiting ? self->slows_waiting : 0);
        if (slows_near) {
            f32 slow_dist_sq = (self->has_slow_dist_sq ? self->slow_dist_sq : 0.0f);
            if (dist_sq < slow_dist_sq && dir.x * self->velocity_x + dir.y * self->velocity_y < 0.95f) {
                limits.acceleration *= (self->has_slow_factor ? self->slow_factor : 0.0f);
            } else if (slows_waiting && LengthSq(self->field_0xe4.x, self->field_0xe4.y) < slow_dist_sq) {
                limits.speed *= 0.5f;
                limits.acceleration *= (self->has_slow_factor ? self->slow_factor : 0.0f);
            }
        }

        CopyLimits(applied, limits);
        if ((self->has_circles ? self->circles : 0)) {
            f32 circle_acceleration = (self->has_circle_acceleration ? self->circle_acceleration : 1.0f);
            f32 circle_speed = (self->has_circle_speed ? self->circle_speed : 1.0f);
            if (self->item_ready && self->entry_index != static_cast<s32>(0x80000001)) {
                CVector2D from;
                {
                    CVector3D position = {self->owner->x, self->owner->y, self->owner->z};
                    fn_710007b430(&from, &position);
                }
                UnkPathEntry_l6ffce4* entry = reinterpret_cast<UnkPathEntry_l6ffce4*>(fn_71006fe07c(
                    reinterpret_cast<UnkUnit1118Object_b69a4*>(self),
                    reinterpret_cast<UnkEntryList_b69a4*>(fn_71006fce10(reinterpret_cast<UnkNavKind2_b66a4*>(self))),
                    self->entry_index));
                CVector2D center;
                fn_710007b430(&center, entry->vf_0x18());
                f32 dx = self->point.x - center.x;
                f32 dy = self->point.y - center.y;
                f32 cross = dy * (from.x - center.x) - dx * (from.y - center.y);
                if (!IsNearZero(cross, 0.1f)) {
                    // Pushes sideways, to the side of the entry it is already on.
                    CVector2D side;
                    if (cross > 0.0f)
                        side = Vec2(-dy, dx);
                    else if (cross < 0.0f)
                        side = Vec2(dy, -dx);
                    else
                        side = Vec2(0.0f, 0.0f);
                    applied.speed = circle_speed * applied.speed;
                    applied.acceleration = limits.acceleration * circle_acceleration;
                    Normalize(side.x, side.y);
                    change.x += circle_acceleration * side.x;
                    change.y += circle_acceleration * side.y;
                }
            }
        }
    }

    f32 amount = Length(change.x, change.y);
    if (amount > applied.acceleration && amount != 0.0f) {
        f32 scale = applied.acceleration / amount;
        change = Vec2(change.x * scale, change.y * scale);
    }
    self->velocity_x += change.x * dt;
    self->velocity_y += change.y * dt;

    u8 collides = (self->has_collides ? self->collides : 0);
    f32 collide_dist_sq = (self->has_collide_dist_sq ? self->collide_dist_sq : 0.0f);
    if (collides && dist_sq > collide_dist_sq) {
        UnkOwnerCollider_l6ffce4* collider = self->owner->collider;
        if (collider)
            fn_7100700734(reinterpret_cast<UnkTU1119_l6ff9c4*>(self), dt, pos, limits.acceleration * (self->has_collide_factor ? self->collide_factor : 0.0f), collider->mask);
    }
    if ((self->has_avoids ? self->avoids : 0)) {
        f32 avoid_factor = (self->has_avoid_factor ? self->avoid_factor : 0.0f);
        fn_7100700734(reinterpret_cast<UnkTU1119_l6ff9c4*>(self), dt, pos, limits.acceleration * avoid_factor, (self->has_avoid_mask ? self->avoid_mask : 0));
    }

    f32 speed = Length(self->velocity_x, self->velocity_y);
    self->speed = speed > applied.speed ? applied.speed : speed;
    if (Length(self->velocity_x, self->velocity_y) > applied.speed) {
        Normalize(self->velocity_x, self->velocity_y);
        self->velocity_x = self->speed * self->velocity_x;
        self->velocity_y = self->speed * self->velocity_y;
    }

    // The point to move to: its own while it holds, else ahead of `pos` along the velocity.
    bool goes_ahead = self->has_holds ? !self->holds : false;
    if (!goes_ahead && !self->field_0xc8) {
        self->goal.x = self->point.x;
        self->goal.y = self->point.y;
    } else {
        f32 reach;
        if (self->has_reach)
            reach = self->reach;
        f32 ahead = reach > 0.0f ? reach : 500.0f;
        CVector2D step = Vec2(self->velocity_x * ahead, self->velocity_y * ahead);
        CVector2D goal = Vec2(pos->x + step.x, pos->y + step.y);
        self->goal.x = goal.x;
        self->goal.y = goal.y;
    }
    self->goal.z = 0.0f;
}
