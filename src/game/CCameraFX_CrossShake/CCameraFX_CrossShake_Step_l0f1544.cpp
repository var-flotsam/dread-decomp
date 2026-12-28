// CCameraFX_CrossShake's unit (tools/tu_map.py unit 2697): moves the camera position around a cross
// shape (a square with its diagonals) at the shake's phase, sideways and up from the view direction,
// then runs the base shake.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/CCameraFX_Shake.h"
#include "types.h"

using base::math::CVector3D;

struct UnkCameraShake_ovb0108;
struct UnkShakePos_ovb0108;

struct UnkCrossShake_l0f1544 {
    u8 pad_0x0[0x34];
    f32 duration;  // 0x34
    u8 pad_0x38[0x18];
    f32 time;          // 0x50
    bool done;         // 0x54
    u8 pad_0x55[3];
    f32 amplitude;     // 0x58
    f32 cycles;        // 0x5c
};


// Moves `to` by `v`.
static inline void Add(CVector3D& to, const CVector3D& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

void fn_71010f1544(UnkCrossShake_l0f1544* self, f32 dt, void* camera, CVector3D* pos, const CVector3D* dir, void* a4,
                   void* a5) {
    if (!self->done) {
        f32 phase = self->time / (self->duration / self->cycles);
        f32 t = fn_71010f3f20(reinterpret_cast<UnkCameraShake_ovb0108*>(self),
                              reinterpret_cast<const UnkShakePos_ovb0108*>(pos), phase - (f32)(s32)phase);
        // Along the path: four edges of lengths 1, sqrt 2, 1, sqrt 2.
        t = t * 4.8284273f - 0.70710677f;
        if (t < 0.0f)
            t += 4.8284273f;
        f32 y, x;
        if (t <= 1.0f) {
            x = (t - 0.5f) * 2.0f;
            y = 1.0f;
        } else if (t <= 2.4142137f) {
            x = ((t - 1.0f) / 1.4142135f - 0.5f) * 2.0f;
            y = x;
        } else if (t <= 3.4142137f) {
            x = (t - 2.4142137f - 0.5f) * 2.0f;
            y = -1.0f;
        } else {
            x = ((t - 3.4142137f) / 1.4142135f - 0.5f) * 2.0f;
            y = x;
        }
        if (self->amplitude > 0.0f) {
            CVector3D side = Cross(*dir, CVector3D{0.0f, 1.0f, 0.0f});
            CVector3D up = Cross(side, *dir);
            Add(*pos, side * x * self->amplitude);
            Add(*pos, up * y * self->amplitude);
        }
    }
    fn_71010f3eb0(reinterpret_cast<UnkMotionShake_l0f1e24*>(self), dt, camera, pos, pos, a4, a5);
}
