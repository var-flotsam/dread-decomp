// CShotVariableSpeedLaunchConfig's unit: the launch set-up. After the base set-up it solves the launch
// speed for the fixed angle (+0x1c, degrees), brings it between the two limits (+0x20, +0x24) and tries the
// trajectory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkVec3fOps.h"
#include "base/math/CVector.h"
#include "types.h"

class CShotLaunchConfig;
struct UnkShotLaunch_ovb0090;

bool CShotLaunchConfig_SetUpLaunch(void* owner, const base::math::Vector3* target, const base::math::Vector3* direction, const base::math::Vector3* origin, bool a,
                   bool b, UnkShotLaunch_ovb0090* out, f32 value);

struct UnkLaunchHit_l9fa164;  // the hit, as a CollisionHit and as the sweep's hit
// Follows a shot's trajectory to what it hits; whether it gets to the target.
bool fn_71009fa164(const CShotLaunchConfig* config, const base::math::Vector3* angles, f32 angle, f32 speed,
                   f32 gravity, const base::math::Vector3* origin, const base::math::Vector3* target,
                   bool must_hit_player, bool checks_radius, f32 check_radius, f32 max_hit_vertical_speed,
                   UnkLaunchHit_l9fa164* hit, bool a12);

struct UnkVariableSpeedConfig_l9ffc90 {
    u8 pad_0x0[0x8];
    f32 max_hit_vertical_speed;  // 0x8
    u8 pad_0xc[0xc];
    f32 gravity;    // 0x18
    f32 angle;      // 0x1c, degrees
    f32 min_speed;  // 0x20
    f32 max_speed;  // 0x24
};

// What the set-up works out (ShotLaunch of game/ShotLaunch.h).
struct UnkVariableSpeedLaunch_l9ffc90 {
    u8 pad_0x0[0x24];
    f32 angle;    // 0x24
    f32 speed;    // 0x28
    f32 gravity;  // 0x2c
    u8 pad_0x30[0x18];
    bool found;   // 0x48
    u8 pad_0x49[7];
    UnkHit_ld5b268 hit;  // 0x50
};
static_assert(__builtin_offsetof(UnkVariableSpeedLaunch_l9ffc90, hit) == 0x50, "layout");

// Solves the speed that brings a shot launched at `angle` to the target, brings it between the two limits and tries
// the trajectory; whether that gets to the target at a speed within the limits.
static inline bool SolveSpeed_l9ffc90(const CShotLaunchConfig* config, const base::math::Vector3* origin,
                                      const base::math::Vector3* target, const base::math::Vector3* angles, f32 gravity,
                                      f32 angle, f32* out_speed, f32 min_speed, f32 max_speed, UnkHit_ld5b268* out_hit,
                                      bool must_hit_player, bool checks_radius, f32 check_radius,
                                      f32 max_hit_vertical_speed) {
    const base::math::CVector2D offset{target->x - origin->x, target->y - origin->y};
    const f32 dy = offset.y;
    const f32 dx = fabsf(offset.x);
    const f32 drop = gravity * dx * dx;
    const f32 height = dy - dx * tanf(angle);
    const f32 cosine = cosf(angle);
    *out_speed = drop / (-2.0f * height * cosine * cosine);
    f32 speed = sqrtf(fabsf(*out_speed));
    speed = !(speed <= min_speed) ? (speed >= max_speed ? max_speed : speed) : min_speed;
    *out_speed = speed;
    const bool reaches = fn_71009fa164(config, angles, angle, speed, gravity, origin, target, must_hit_player,
                                       checks_radius, check_radius, max_hit_vertical_speed,
                                       reinterpret_cast<UnkLaunchHit_l9fa164*>(out_hit), false);
    const bool in_range = (speed >= min_speed) & (speed <= max_speed);
    return reaches && in_range;
}

bool fn_71009ffc90(UnkVariableSpeedConfig_l9ffc90* self, const base::math::Vector3* origin, const base::math::Vector3* target,
                   const base::math::Vector3* angles, bool must_hit_player, bool checks_radius,
                   UnkVariableSpeedLaunch_l9ffc90* out, f32 check_radius) {
    if (!CShotLaunchConfig_SetUpLaunch(self, origin, target, angles, must_hit_player, checks_radius,
                                       reinterpret_cast<UnkShotLaunch_ovb0090*>(out), check_radius))
        return false;
    const f32 gravity = self->gravity;
    out->gravity = gravity;
    const f32 angle = (f32)((f64)self->angle * 3.14159265358979323846 / 180.0);
    out->angle = angle;
    if (!SolveSpeed_l9ffc90(reinterpret_cast<const CShotLaunchConfig*>(self), origin, target, angles, gravity, angle,
                            &out->speed, self->min_speed, self->max_speed, &out->hit, must_hit_player, checks_radius,
                            check_radius, self->max_hit_vertical_speed))
        return false;
    out->found = true;
    return true;
}
