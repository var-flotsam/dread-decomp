// Transforms a point by a 4x4 float matrix with the perspective divide: the translation column
// is added to each row's dot product and every component is scaled by 1 / w.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMat4f.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 TransformPointByMatrixWithPerspectiveDivide(const UnkMat4f* m, const base::math::Vector3* v) {
    f32 x = m->m[0][3] + (v->x * m->m[0][0] + v->y * m->m[0][1] + v->z * m->m[0][2]);
    f32 y = m->m[1][3] + (v->x * m->m[1][0] + v->y * m->m[1][1] + v->z * m->m[1][2]);
    f32 z = m->m[2][3] + (v->x * m->m[2][0] + v->y * m->m[2][1] + v->z * m->m[2][2]);
    f32 w = m->m[3][3] + (v->x * m->m[3][0] + v->y * m->m[3][1] + v->z * m->m[3][2]);
    f32 iw = 1.0f / w;
    base::math::Vector3 r;
    r.x = x * iw;
    r.y = y * iw;
    r.z = z * iw;
    return r;
}
