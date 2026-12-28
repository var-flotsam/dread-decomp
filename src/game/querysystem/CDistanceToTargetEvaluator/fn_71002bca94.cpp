// How close the second object is, from 1 at the near limit (at 0x20) down to 0 at the far limit
// (at 0x24): the distance between the first object's position (values at 0x44, 0x54, 0x64) and
// the second's, clamped to the limits and scaled. Returns 0 without a position object or with limits
// that aren't ordered and non-negative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkLimits_2bca94 {
    u8 pad_0x0[0x20];
    f32 field_0x20;
    f32 field_0x24;
};

f32 CDistanceToTargetEvaluator_ComputeNormalizedProximity(UnkLimits_2bca94* self, UnkActor* first, UnkActor* second) {
    f32 result = 0.0f;
    UnkActor* target = fn_7100d7c990(first);
    if (target) {
        f32 tx = target->field_0x44;
        f32 ty = target->field_0x54;
        f32 tz = target->field_0x64;
        f32 sx = second->field_0x44;
        f32 sy = second->field_0x54;
        f32 sz = second->field_0x64;
        f32 dx = tx - sx;
        f32 dy = ty - sy;
        f32 dz = tz - sz;
        f32 distance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
        f32 near = self->field_0x20;
        if (near >= 0.0f) {
            f32 far = self->field_0x24;
            if (far > 0.0f && near < far) {
                f32 upper = far <= distance ? far : distance;
                f32 clamped = (__builtin_isless(near, distance) || __builtin_isunordered(near, distance)) ? upper : near;
                result = 1.0f - (clamped - near) / (far - near);
            }
        }
    }
    return result;
}
