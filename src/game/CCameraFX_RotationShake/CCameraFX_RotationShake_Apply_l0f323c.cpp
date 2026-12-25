// CCameraFX_RotationShake's unit (tools/tu_map.py unit 2700): tilts the camera's angles about the shake axis
// while the shake runs, keeping the camera's distance from the origin when asked to, then runs the base shake.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CCameraFX_Shake.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU53.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkRotationShake_l0f323c {
    u8 pad_0x0[0x18];
    base::math::CVector3D axis;  // 0x18: the shake axis, in degrees
    u8 pad_0x24[0x10];
    f32 duration;  // 0x34
    u8 pad_0x38[0x18];
    f32 elapsed;   // 0x50
    bool finished;  // 0x54
    u8 pad_0x55[3];
    f32 strength;  // 0x58
    u8 pad_0x5c[4];
    const char* curve;  // 0x60
    u8 pad_0x68[0x28];
    bool keep_distance;  // 0x90
};

static inline f32 Saturate(f32 t) {
    return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
}

// `v` turned by the angles.
static inline base::math::Vector3 Rotate(const base::math::Vector3& v, const base::math::Vector3& angles) {
    return fn_710007a450(const_cast<base::math::Vector3*>(&v), &angles);
}

static const f32 kDegToRad = 0.017453292f;

void fn_71010f323c(UnkRotationShake_l0f323c* self, f32 dt, void* camera, base::math::CVector3D* pos, base::math::Vector3* rot, void* arg4,
                   void* arg5) {
    if (!self->finished) {
        f32 weight = 1.0f;
        if (self->curve && *self->curve)
            weight = fn_7100076020(Saturate(self->elapsed / self->duration), self->curve);
        f32 amount = fn_71010f3f20(reinterpret_cast<UnkCameraShake_ovb0108*>(self),
                                   reinterpret_cast<const UnkShakePos_ovb0108*>(pos), weight);
        if (self->strength > 0.0f) {
            f32 x = self->axis.y;
            f32 y = self->axis.x;
            f32 z = self->axis.z;
            f32 inv = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
            f32 nx = x * inv;
            f32 ny = y * inv;
            f32 nz = z * inv;
            f32 scale = amount * self->strength;
            f32 sx = scale * nx;
            f32 sy = scale * ny;
            f32 sz = scale * nz;
            // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
            base::math::Vector3 angles =
                reinterpret_cast<base::math::Vector3 (*)(const base::math::Vector3&)>(fn_710007a7f0)(*rot);
            base::math::Vector3 v = Rotate(base::math::Vector3(0.0f, 0.0f, 1.0f),
                                           base::math::Vector3(sx * -kDegToRad, sy * -kDegToRad, sz * kDegToRad));
            v = Rotate(v, angles);
            if (self->keep_distance && fn_7100dec788(g_unk_7101d47310)) {
                f32 dx = 0.0f - pos->x;
                f32 dy = 0.0f - pos->y;
                f32 dz = 0.0f - pos->z;
                f32 distance = sqrtf(dx * dx + dy * dy + dz * dz);
                *pos = base::math::CVector3D{0.0f - distance * v.x, 0.0f - distance * v.y, 0.0f - distance * v.z};
            }
            *rot = v;
        }
    }
    fn_71010f3eb0(reinterpret_cast<UnkMotionShake_l0f1e24*>(self), dt, camera, pos, pos, arg4, arg5);
}
