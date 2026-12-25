// In the CKraidSpikeMovablePlatformComponent unit: fn_7100608994 writes the platform's displacement
// for a step of `dt` (the speed at +0x258 along -x) unless the game is paused (fn_7100deabe4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::math::CVector3D;

struct UnkKraidSpikePlatform_608994 {
    u8 pad_0x0[0x258];
    f32 speed;
};

void CKraidSpikeMovablePlatformComponent_ComputeMotionDisplacement(UnkKraidSpikePlatform_608994* self, void*, void*, f32 dt, CVector3D* out) {
    if (!fn_7100deabe4(g_unk_7101d47310)) {
        f32 x = -(self->speed * dt);
        f32 zero = dt * 0.0f;
        out->x = x;
        out->y = zero;
        out->z = zero;
    }
}
