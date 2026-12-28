// CMovementComponent unit (tools/tu_map.py unit 2688): turns a rotation, given as angles, so that it
// stands on the movement's up vector.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164ceb8;

struct UnkEnemyMovement_cd7ec;  // the movement as fn_71010cd7ec names it

struct UnkMovement_l0d2cf4 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x20];
    base::math::Vector3 up;  // 0x58
};

// Column `i` of a row-major matrix: one of its axes.
inline base::math::Vector3 Column(const base::math::Matrix44& m, int i) {
    return base::math::Vector3(m.m[i], m.m[4 + i], m.m[8 + i]);
}

base::math::Vector3 fn_71010d2cf4(UnkEnemyMovement_cd7ec* movement, const base::math::Vector3& angles, f32) {
    UnkMovement_l0d2cf4* self = reinterpret_cast<UnkMovement_l0d2cf4*>(movement);
    base::math::Matrix44 rotation = fn_7100078fc8(angles);
    base::math::Vector3 up = self->up;
    base::math::Vector3 forward = Column(rotation, 1);
    base::math::Vector3 side(0.0f, 0.0f, 0.0f);
    side.x = forward.y * up.z - forward.z * up.y;
    side.y = forward.z * up.x - up.z * forward.x;
    side.z = up.y * forward.x - forward.y * up.x;
    if (!fn_71007ea32c(self->owner)) {
        if (!IsNear(fabsf(Dot(Column(rotation, 1), self->up)), 1.0f)) {
            side = Cross(Column(rotation, 1), up);
            forward = Cross(up, side);
        } else {
            forward = Cross(up, Column(rotation, 0));
            side = Cross(forward, up);
        }
    }
    base::math::Matrix44 basis;
    fn_71000769f0(&basis, &side, &forward, &up, &g_unk_710164ceb8);
    return fn_7100079b18(reinterpret_cast<Transform*>(&basis), angles.z);
}
