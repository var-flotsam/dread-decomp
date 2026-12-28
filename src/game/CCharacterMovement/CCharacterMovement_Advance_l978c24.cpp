// CCharacterMovement (unit 1445): advances a movement's transform: the start transform times the
// relative matrix, rescaled to `scale` (or normalized when it is 1), moved by the offset plus
// velocity * t + acceleration * t^2 / 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The flags a new matrix clears (set elsewhere).
__attribute__((visibility("hidden"))) extern u32 g_unk_717273a7d0;

struct UnkMoveBody_l9698f8 {
    f32 field_0x0;  // the elapsed time
    u8 pad_0x4[0x68];
    base::math::Vector3 field_0x6c;  // the offset added to the position
    base::math::Matrix44 field_0x78;  // the relative matrix
    Transform field_0xb8;  // the start transform
};
static_assert(__builtin_offsetof(UnkMoveBody_l9698f8, field_0xb8) == 0xb8, "UnkMoveBody_l9698f8 layout");

// Whether two values are equal within the tolerance.
inline bool Near_l978c24(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

// The vector scaled, the factor first.
inline base::math::Vector3 operator*(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

void fn_7100978c24(UnkMoveBody_l9698f8* self, void* velocity_arg, void* accel_arg, f32 scale) {
    const base::math::Vector3* velocity = static_cast<const base::math::Vector3*>(velocity_arg);
    const base::math::Vector3* accel = static_cast<const base::math::Vector3*>(accel_arg);
    base::math::Matrix44 m = fn_71000127c8(self->field_0xb8.GetMatrix(), self->field_0x78);
    if (scale == 1.0f) {
        fn_71000774fc(reinterpret_cast<Transform*>(&m));
    } else if (scale > 1e-7f) {
        base::math::Vector3 s = fn_7100076cec(reinterpret_cast<Transform*>(&m));
        if ((!Near_l978c24(s.x, scale) || !Near_l978c24(s.y, scale) || !Near_l978c24(s.z, scale)) && s.x > 1e-5f &&
            s.y > 1e-5f && s.z > 1e-5f) {
            base::math::CopyMatrix(&m, fn_71000127c8(m, fn_7100079138(scale / s.x, scale / s.y, scale / s.z)));
        }
    }

    base::math::Vector3 position = self->field_0xb8.GetTranslation() + self->field_0x6c;
    const f32 t = self->field_0x0;
    position = position + t * *velocity + (t * t) * (*accel * 0.5f);
    m.m[3] = position.x;
    m.m[7] = position.y;
    m.m[11] = position.z;

    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(self->field_0xb8.m), m);
    self->field_0xb8.flags = (self->field_0xb8.flags | 8) & ~g_unk_717273a7d0;
}
