// CSluggerSpitAttack: works out the spit's launch direction (a cached unit vector at the tuned angle,
// mirrored to the side the transformed up axis points to), its angle and two more tunables.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/Vector3.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkTU54.h"

#include <math.h>

struct UnkSpitTunables {
    u8 pad_0x0[0xec];
    f32 field_0xec;
    f32 field_0xf0;
    u8 pad_0xf4[0x8];
    f32 field_0xfc;
};

struct UnkSluggerSpitAttack_l6c20cc {
    u8 pad_0x0[0x28];
    UnkSpitTunables* field_0x28;
};

inline bool IsNear(const f32& value, const f32& target) {
    return value + 0.001f >= target && value - 0.001f <= target;
}

inline base::math::Vector3 Rotate(const base::math::Vector3& axis, const base::math::Vector3* dir) {
    return fn_710007a450((void*)&axis, dir);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006c20cc(UnkSluggerSpitAttack_l6c20cc* self, const base::math::Vector3* dir, base::math::CVector3D* outDir,
                   f32* outAngle, f32* outA, f32* outB) {
    base::math::Vector3 side = Rotate(base::math::Vector3(0.0f, 0.0f, 1.0f), dir);

    f32 angle = (f32)(self->field_0x28->field_0xf0 * 3.141592653589793 / 180.0);

    base::math::CVector3D& cached = g_unk_7172707b90;
    if (IsNear(cached.x, g_unk_710164779c.x) && IsNear(cached.y, g_unk_710164779c.y) &&
        IsNear(cached.z, g_unk_710164779c.z)) {
        cached.x = cosf(angle);
        cached.y = sinf(angle);
        cached.z = 0.0f;
    }

    outDir->x = cached.x;
    outDir->y = cached.y;
    outDir->z = cached.z;
    outDir->x *= (f32)((side.x > 0.0f) - (side.x < 0.0f));

    *outAngle = angle;
    *outA = self->field_0x28->field_0xec;
    *outB = self->field_0x28->field_0xfc;
}
