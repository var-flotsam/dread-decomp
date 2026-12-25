// The matrix of a transform (Transform, include/game/UnkXformNode.h), rebuilt from its
// translation, rotation angles and scale (fn_71000791a8) when it is not valid; the angles and
// scale are derived from the old matrix first if they are not cached yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"

static inline void SetMatrix(Transform* x, const base::math::Matrix44& r) {
    for (int i = 0; i < 16; ++i)
        reinterpret_cast<a_u32*>(x->m)[i] = reinterpret_cast<const a_u32*>(r.m)[i];
}

const base::math::Matrix44& fn_710002614c(const base::math::Matrix44* m) {
    Transform* x = reinterpret_cast<Transform*>(const_cast<base::math::Matrix44*>(m));
    if (!(x->flags & 8)) {
        SetMatrix(x, fn_71000791a8(x->GetTranslation(), x->GetAngle(), x->GetScale()));
        x->flags |= 8;
    }
    return *m;
}
