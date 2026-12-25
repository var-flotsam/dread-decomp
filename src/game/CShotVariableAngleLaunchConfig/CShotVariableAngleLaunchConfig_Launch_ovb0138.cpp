// CShotVariableAngleLaunchConfig's unit (tools/tu_map.py): the launch set-up. After the base set-up
// (fn_71009fa098, src/game/CShotLaunchConfig/CShotLaunchConfig_Launch_ovb0090.cpp) it picks the launch
// speed (+0x1c, or +0x2c up close, blended between the two distances at +0x30 and +0x34 when +0x28 is
// set) and solves the angle between the two limits (+0x20, +0x24, in degrees) with fn_71009fed3c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkShotLaunch_ovb0090;
bool CShotLaunchConfig_SetUpLaunch(void* owner, const base::math::Vector3* target, const base::math::Vector3* direction, const base::math::Vector3* origin, bool a,
                   bool b, UnkShotLaunch_ovb0090* out, f32 value);

struct UnkVariableAngleConfig_ovb0138 {
    u8 pad_0x0[0x8];
    f32 fMaxHitVerticalSpeed;
    u8 pad_0xc[0xc];
    f32 fGravity;
    f32 speed;          // 0x1c
    f32 min_angle;      // 0x20, degrees
    f32 max_angle;      // 0x24, degrees
    bool by_distance;   // 0x28
    f32 near_speed;     // 0x2c
    f32 near_dist;      // 0x30
    f32 far_dist;       // 0x34
};

struct UnkVariableAngleLaunch_ovb0138 {
    u8 pad_0x0[0x24];
    u8 field_0x24[4];
    f32 speed;       // 0x28
    f32 field_0x2c;
    u8 pad_0x30[0x18];
    bool launched;   // 0x48
    u8 pad_0x49[7];
    u8 field_0x50[8];
};

bool fn_71009fed3c(UnkVariableAngleConfig_ovb0138* self, const base::math::Vector3* origin,
                   const base::math::Vector3* target, const base::math::Vector3* angles, f32 gravity, f32 speed,
                   void* out_angle, f32 min_angle, f32 max_angle, void* out_hit, bool clamps, bool must_hit_player,
                   bool checks_radius, f32 check_radius, f32 max_hit_vertical_speed);

static inline f32 Lerp(f32 t, f32 a, f32 b) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return (1.0f - t) * a + t * b;
}

bool CShotVariableAngleLaunchConfig_SetUpLaunch(UnkVariableAngleConfig_ovb0138* self, const base::math::Vector3* target, const base::math::Vector3* direction,
                   const base::math::Vector3* origin, bool a, bool b, UnkVariableAngleLaunch_ovb0138* out, f32 value) {
    if (!CShotLaunchConfig_SetUpLaunch(self, target, direction, origin, a, b, reinterpret_cast<UnkShotLaunch_ovb0090*>(out), value))
        return false;
    f32 f18 = self->fGravity;
    out->field_0x2c = f18;
    out->speed = self->speed;
    if (self->by_distance) {
        f32 near = self->near_dist * self->near_dist;
        f32 dy = direction->y - target->y;
        f32 d = __builtin_fabsf(direction->x - target->x) + dy * (dy > 0.0f ? 2.0f : 0.5f);
        d = d > 0.0f ? d : 0.0f;
        d = d * d;
        if (d < near) {
            out->speed = self->near_speed;
        } else {
            f32 far = self->far_dist * self->far_dist;
            if (d < far)
                out->speed = Lerp((d - near) / (far - near), self->near_speed, self->speed);
        }
    }
    f32 min_angle = (f32)((f64)self->min_angle * 3.14159265358979323846 / 180.0);
    f32 max_angle = (f32)((f64)self->max_angle * 3.14159265358979323846 / 180.0);
    if (!fn_71009fed3c(self, target, direction, origin, f18, out->speed, out->field_0x24, min_angle, max_angle,
                       out->field_0x50, true, a, b, value, self->fMaxHitVerticalSpeed))
        return false;
    out->launched = true;
    return true;
}
