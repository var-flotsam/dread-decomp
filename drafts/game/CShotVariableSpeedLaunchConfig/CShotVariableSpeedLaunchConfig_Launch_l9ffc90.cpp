// CShotVariableSpeedLaunchConfig's unit: the launch set-up. After the base set-up it solves the launch
// speed for the fixed angle (+0x1c, degrees), clamps it to [+0x20, +0x24] and hands it to fn_71009fa164.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkShotLaunch_ovb0090;
bool CShotLaunchConfig_SetUpLaunch(void* owner, const base::math::Vector3* target, const base::math::Vector3* direction, const base::math::Vector3* origin, bool a,
                   bool b, UnkShotLaunch_ovb0090* out, f32 value);

struct UnkVariableSpeedConfig_l9ffc90 {
    u8 pad_0x0[0x8];
    f32 field_0x8;
    u8 pad_0xc[0xc];
    f32 gravity;    // 0x18
    f32 angle;      // 0x1c, degrees
    f32 min_speed;  // 0x20
    f32 max_speed;  // 0x24
};

struct UnkVariableSpeedLaunch_l9ffc90 {
    u8 pad_0x0[0x24];
    f32 angle;       // 0x24
    f32 speed;       // 0x28
    f32 gravity;     // 0x2c
    u8 pad_0x30[0x18];
    bool launched;   // 0x48
    u8 pad_0x49[7];
    u8 field_0x50[8];
};

bool fn_71009fa164(UnkVariableSpeedConfig_l9ffc90* self, const base::math::Vector3* origin, const base::math::Vector3* target,
                   const base::math::Vector3* direction, bool a, bool b, void* out, bool c, f32 angle, f32 speed,
                   f32 gravity, f32 value, f32 f4);

extern "C" float tanf(float);
extern "C" float cosf(float);
extern "C" float sqrtf(float);

bool fn_71009ffc90(UnkVariableSpeedConfig_l9ffc90* self, const base::math::Vector3* target, const base::math::Vector3* direction,
                   const base::math::Vector3* origin, bool a, bool b, UnkVariableSpeedLaunch_l9ffc90* out, f32 value) {
    if (!CShotLaunchConfig_SetUpLaunch(self, target, direction, origin, a, b, reinterpret_cast<UnkShotLaunch_ovb0090*>(out), value))
        return false;
    f32 gravity = self->gravity;
    out->gravity = gravity;
    f32 angle = (f32)((f64)self->angle * 3.14159265358979323846 / 180.0);
    out->angle = angle;
    f32 f8 = self->field_0x8;
    void* path = out->field_0x50;
    f32 min_speed = self->min_speed;
    f32 max_speed = self->max_speed;
    f32 dy = direction->y - target->y;
    f32 dx = __builtin_fabsf(direction->x - target->x);
    f32 drop = gravity * dx * dx;
    f32 height = dy - tanf(angle) * dx;
    f32 c = cosf(angle);
    out->speed = drop / (-2.0f * height * c * c);
    f32 speed = sqrtf(__builtin_fabsf(out->speed));
    speed = !(speed <= min_speed) ? (speed >= max_speed ? max_speed : speed) : min_speed;
    out->speed = speed;
    if (!fn_71009fa164(self, origin, target, direction, a, b, path, false, angle, speed, gravity, value, f8))
        return false;
    if (speed >= min_speed && speed <= max_speed) {
        out->launched = true;
        return true;
    }
    return false;
}
