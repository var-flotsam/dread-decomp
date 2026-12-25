// CShotVariableSpeedLaunchConfig's unit: the launch set-up. After the base set-up it solves the launch
// speed for the fixed angle (+0x1c, degrees), brings it between the two limits (+0x20, +0x24) and tries the
// trajectory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

class CShotLaunchConfig;
struct UnkShotLaunch_ovb0090;

bool CShotLaunchConfig_SetUpLaunch(void* owner, const base::math::Vector3* target, const base::math::Vector3* direction, const base::math::Vector3* origin, bool a,
                   bool b, UnkShotLaunch_ovb0090* out, f32 value);

// Follows a shot's trajectory to what it hits; whether it gets to the target.
bool fn_71009fa164(const CShotLaunchConfig* config, const base::math::Vector3* angles, const base::math::Vector3* origin,
                   const base::math::Vector3* target, bool must_hit_player, bool checks_radius, UnkHit_ld5b268* hit,
                   bool a7, f32 angle, f32 speed, f32 gravity, f32 check_radius, f32 max_hit_vertical_speed);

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

bool fn_71009ffc90(UnkVariableSpeedConfig_l9ffc90* self, const base::math::Vector3* origin, const base::math::Vector3* target,
                   const base::math::Vector3* angles, bool must_hit_player, bool checks_radius,
                   UnkVariableSpeedLaunch_l9ffc90* out, f32 check_radius) {
    if (CShotLaunchConfig_SetUpLaunch(self, origin, target, angles, must_hit_player, checks_radius,
                                      reinterpret_cast<UnkShotLaunch_ovb0090*>(out), check_radius)) {
        f32 gravity = self->gravity;
        out->gravity = gravity;
        f32 angle = (f32)((f64)self->angle * 3.14159265358979323846 / 180.0);
        out->angle = angle;

        // The speed that brings a shot launched at the angle to the target, within the limits.
        f32 dy = target->y - origin->y;
        f32 dx = fabsf(target->x - origin->x);
        f32 max_hit_vertical_speed = self->max_hit_vertical_speed;
        UnkHit_ld5b268* hit = &out->hit;
        f32 min_speed = self->min_speed;
        f32 max_speed = self->max_speed;
        f32 drop = gravity * dx * dx;
        f32 height = dy - dx * tanf(angle);
        f32 cosine = cosf(angle);
        out->speed = drop / (-2.0f * height * cosine * cosine);
        f32 speed = sqrtf(fabsf(out->speed));
        speed = !(speed <= min_speed) ? (speed >= max_speed ? max_speed : speed) : min_speed;
        out->speed = speed;
        if (fn_71009fa164(reinterpret_cast<const CShotLaunchConfig*>(self), angles, origin, target, must_hit_player,
                          checks_radius, hit, false, angle, speed, gravity, check_radius, max_hit_vertical_speed)) {
            if (speed >= min_speed && speed <= max_speed) {
                out->found = true;
                return true;
            }
        }
    }
    return false;
}
