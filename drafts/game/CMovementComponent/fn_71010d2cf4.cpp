// CMovementComponent unit (tools/tu_map.py unit 2688): the angles that turn a rotation (given as
// angles) to stand on the movement's up vector (+0x58): the basis is rebuilt around up from the
// rotation's second column (its first when that is nearly parallel to up), unless the owner
// answers fn_71007ea32c. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

void* fn_71007ea32c(void* actor);
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
__attribute__((visibility("hidden"))) extern const base::math::CVector3D g_unk_710164ceb8;

struct UnkMovement_l0d2cf4 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x20];
    base::math::CVector3D up;  // 0x58
};

// A column of the rotation part of a row-major matrix.
inline base::math::CVector3D Column(const base::math::Matrix44& m, int i) {
    return base::math::CVector3D(m.m[i], m.m[4 + i], m.m[8 + i]);
}

base::math::CVector3D fn_71010d2cf4(UnkMovement_l0d2cf4* self, const base::math::CVector3D* angles) {
    base::math::Matrix44 rotation = fn_7100078fc8(reinterpret_cast<const base::math::CVector3D&>(*angles));
    base::math::CVector3D up = self->up;
    base::math::CVector3D forward = Column(rotation, 1);
    base::math::CVector3D side = Cross(forward, up);
    if (!fn_71007ea32c(self->owner)) {
        f32 d = fabsf(Dot(Column(rotation, 1), self->up));
        f32 low = d - 0.001f;
        f32 high = d + 0.001f;
        if (high >= 1.0f && low <= 1.0f) {
            forward = Cross(up, Column(rotation, 0));
            side = Cross(forward, up);
        } else {
            side = Cross(Column(rotation, 1), up);
            forward = Cross(up, side);
        }
    }
    base::math::Matrix44 basis;
    fn_71000769f0(&basis, &side, &forward, &up, &g_unk_710164ceb8);
    return fn_7100079b18(reinterpret_cast<Transform*>(&basis), angles->z);
}
