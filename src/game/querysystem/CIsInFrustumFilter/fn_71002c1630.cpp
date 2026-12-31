// build-flags: debug-info
// CIsInFrustumFilter's unit: whether the target's position, moved along its transform's third column by the
// value at +0x14 and along its second column by the one at +0x18, is off screen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;
using base::math::Matrix44;

struct UnkTarget_2c1630 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkSelf_2c1630 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    f32 field_0x18;
};

static inline Vector3 Column1(Transform& xform) {
    const Matrix44& m = xform.GetMatrix();
    return Vector3(m.m[1], m.m[5], m.m[9]);
}

static inline Vector3 Column2(Transform& xform) {
    const Matrix44& m = xform.GetMatrix();
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

u32 fn_71002c1630(UnkSelf_2c1630* self, void* unused, UnkTarget_2c1630* target) {
    Vector3 point = target->xform.GetTranslation();
    point = Column2(target->xform) * self->field_0x14 + point;
    point = Column1(target->xform) * self->field_0x18 + point;
    return ~IsPositionOnScreen(g_unk_7101d47300, &point, 0, 0) & 1;
}
