// Follows a transform (Transform, include/game/UnkXformNode.h): when its matrix differs from the
// copy kept at +0xa4, passes its translation to the sphere at +0x20 (fn_7100216978) and takes a
// new copy of the matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSphere.h"
#include "game/UnkXformNode.h"

struct UnkXformFollower {
    u8 pad_0x0[0x20];
    UnkSphere sphere_0x20;
    u8 pad_0x70[0x34];
    base::math::Matrix44 matrix;  // 0xa4
};

void PassXformTranslationToSphereOnMatrixChange(UnkXformFollower* self, Transform* x) {
    if (__builtin_memcmp(&x->GetMatrix(), &self->matrix, sizeof(base::math::Matrix44)) == 0)
        return;
    base::math::Vector3 t = x->GetTranslation();
    fn_7100216978(&self->sphere_0x20, &t);
    base::math::CopyMatrix(&self->matrix, x->GetMatrix());
}
