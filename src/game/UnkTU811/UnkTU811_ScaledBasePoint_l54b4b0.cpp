// UnkTU811: picks the E.M.M.I.'s base point for its current state, scales it and returns it as a point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEmmyAI_l54b93c.h"
#include "game/UnkEmmyScaledPoint.h"
#include "base/math/Vector3.h"
#include "game/UnkTU811.h"


extern f32 g_unk_7101a482c0;
extern f32 g_unk_7101a482c4;

base::math::UnkVector4D fn_710054b4b0(UnkEmmyAI_l54b93c* self) {
    base::math::Vector3 v;
    if (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)) ||
        fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self))) {
        v = *reinterpret_cast<const base::math::Vector3*>(fn_7100572110(0));
    } else if (fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self))) {
        v = *reinterpret_cast<const base::math::Vector3*>(fn_7100572110(1));
    } else if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self))) {
        v = *reinterpret_cast<const base::math::Vector3*>(fn_7100572110(2));
        f32 t = self->timer;
        f32 lo = g_unk_7101a482c0;
        if (t > lo) {
            f32 range = g_unk_7101a482c4;
            if (t <= lo + range) {
                f32 f = 1.0f - (t - lo) / range;
                v.x = f * v.x;
                v.y = f * v.y;
                v.z = f * v.z;
            }
        }
    } else {
        v = base::math::Vector3(0.0f, 0.0f, 0.0f);
    }
    f32 scale = self->source->vf_0xd8()->scale;
    f32 ox = scale * v.x;
    f32 oy = scale * v.y;
    f32 oz = scale * v.z;
    return base::math::UnkVector4D(ox, oy, oz, 1.0f);
}
