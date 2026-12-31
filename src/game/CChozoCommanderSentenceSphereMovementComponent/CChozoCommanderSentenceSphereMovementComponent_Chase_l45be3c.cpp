// build-flags: debug-info
// CChozoCommanderSentenceSphereMovementComponent's unit: the sphere's per-frame update. While it is active it
// grows its radius toward the definition's maximum, then turns its velocity in the horizontal plane toward the
// target point (kept over a blocking actor), at most the definition's turn rate.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CProjectileMovement.h"
#include "game/UnkVec3Bits.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkClamper;
struct UnkSentenceSphere_b61a2;
UnkVec3Bits CChozoCommanderSentenceSphereMovementComponent_GetClampedTargetPosition(UnkClamper* self);
void CChozoCommanderSentenceSphereMovementComponent_ApplyRadius(UnkSentenceSphere_b61a2* self);

struct UnkSphereDef_l45be3c {
    u8 pad_0x0[0x138];
    f32 turn_speed;      // 0x138
    f32 initial_radius;  // 0x13c
    f32 min_radius;      // 0x140
    f32 max_radius;      // 0x144
    f32 time_to_min;     // 0x148
    f32 time_to_max;     // 0x14c
};

struct UnkSpherePosed_l45be3c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkSphereBlockerHolder_l45be3c {
    u8 pad_0x0[0x10];
    UnkSpherePosed_l45be3c* actor;  // 0x10
};

struct UnkSentenceSphere_l45be3c {
    u8 pad_0x0[0x30];
    UnkSpherePosed_l45be3c* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkSphereBlockerHolder_l45be3c* blocker;  // 0x230
    u8 pad_0x238[0x4b8 - 0x238];
    Vector3 velocity;  // 0x4b8
    u8 pad_0x4c4[0x5d0 - 0x4c4];
    UnkSphereDef_l45be3c* def;  // 0x5d0
    s32 state;                  // 0x5d8
    f32 radius;                 // 0x5dc
    u8 pad_0x5e0[4];
    f32 time;  // 0x5e4

    // Grows the radius for `dt` at the pace that takes it from `from` to `to` in `duration`, up to the maximum.
    void Grow(const f32& from, const f32& to, const f32& duration, f32 dt) {
        radius += (to - from) * dt / duration;
        radius = radius < def->max_radius ? radius : def->max_radius;
    }
};
static_assert(__builtin_offsetof(UnkSentenceSphere_l45be3c, velocity) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkSentenceSphere_l45be3c, time) == 0x5e4, "layout");


static inline f32 ClampUnit(f32 v) {
    return v <= -1.0f ? -1.0f : (!(v >= 1.0f) ? v : 1.0f);
}

void fn_710045be3c(UnkSentenceSphere_l45be3c* self, f32 dt) {
    fn_7100ac40fc(reinterpret_cast<UnkChargeComponent*>(self), dt);
    if (self->state != 1)
        return;

    self->time += dt;
    UnkSphereDef_l45be3c* def = self->def;
    if (self->radius < def->max_radius) {
        if (self->radius < def->min_radius)
            self->Grow(def->initial_radius, def->min_radius, def->time_to_min, dt);
        else
            self->Grow(def->min_radius, def->max_radius, def->time_to_max, dt);
        CChozoCommanderSentenceSphereMovementComponent_ApplyRadius(reinterpret_cast<UnkSentenceSphere_b61a2*>(self));
    }

    UnkVec3Bits clamped = CChozoCommanderSentenceSphereMovementComponent_GetClampedTargetPosition(reinterpret_cast<UnkClamper*>(self));
    Vector3& target = reinterpret_cast<Vector3&>(clamped);
    Vector3 position = self->owner->xform.GetTranslation();
    Vector3 offset(target.x - position.x, target.y - position.y, target.z - position.z);
    f32 goal_y = target.y;
    f32 goal_x = target.x;
    f32 distance = Length(offset);

    f32 speed = Length(self->velocity);
    Vector3 origin = self->owner->xform.GetTranslation();
    origin.z = 0.0f;
    f32 inv_speed = 1.0f / speed;
    Vector3 heading(inv_speed * self->velocity.x, inv_speed * self->velocity.y, inv_speed * self->velocity.z);

    // On the way to the target the sphere stays above the blocking actor.
    Vector3 dir = heading;
    target.z = 0.0f;
    if (self->blocker && self->blocker->actor) {
        const f32 origin_x = origin.x;
        Vector3 blocker = self->blocker->actor->xform.GetTranslation();
        if (((origin_x > blocker.x && goal_x < blocker.x) || (origin_x < blocker.x && goal_x > blocker.x)) &&
            goal_y < blocker.y + 410.0f + self->radius) {
            target = blocker;
            target.z = 0.0f;
            goal_x = blocker.x;
            goal_y = self->radius + 410.0f + blocker.y;
            target.y = goal_y;
        }
    }

    Vector3 to = Normalized(Vector3(goal_x, goal_y, 0.0f) - origin);
    f32 angle = acosf(ClampUnit(Dot(dir, to)));

    f32 turn_speed = self->def->turn_speed;
    f32 ramped = turn_speed * self->time * 0.5f;
    f32 limit = distance < 500.0f ? turn_speed : ramped;
    limit = limit < turn_speed ? limit : turn_speed;
    f32 step = angle > limit * dt ? limit * dt : angle;

    // Turn to the side of the velocity the target is on.
    f32 side = Dot(to, Cross(dir, -Vector3(0.0f, 0.0f, 1.0f)));
    Vector3 turned = RotateVec3AboutZ(dir, side < 0.0f ? -step : step);
    f32 velocity_z = speed * 0.0f;
    f32 velocity_y = speed * turned.y;
    f32 velocity_x = speed * turned.x;
    self->velocity.x = velocity_x;
    self->velocity.y = velocity_y;
    self->velocity.z = velocity_z;
}
