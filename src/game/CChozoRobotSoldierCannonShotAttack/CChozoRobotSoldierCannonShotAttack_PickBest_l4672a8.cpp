// CChozoRobotSoldierCannonShotAttack unit: scores a candidate cannon transform by how well its x axis
// points at the target on the 2D plane, keeping the best one seen so far.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkCannonShotAim {
    u8 pad_0x0[0x8];
    const Matrix44* frame;  // 0x8: the frame fn_71004674d8 aims from
    CVector2D* field_0x10;
};

bool fn_71004672a8(UnkCannonShotAim* self, f32 value, f32* bestScore, f32* bestValue,
                   Matrix44* bestMatrix) {
    Matrix44 m = fn_71004674d8(self, *self->frame, value);
    const CVector2D* target = self->field_0x10;

    // The translation column, then the x axis column, each projected onto the plane.
    CVector3D column = {m.m[3], m.m[7], m.m[11]};
    CVector2D projected;
    fn_710007b430(&projected, &column);
    CVector2D dir = {target->x - projected.x, target->y - projected.y};
    f32 dirLength = base::math::Length(dir);
    if (dirLength != 0.0f) {
        f32 inv = 1.0f / dirLength;
        dir.x = dir.x * inv;
        dir.y = dir.y * inv;
    }

    column = {m.m[0], m.m[4], m.m[8]};
    fn_710007b430(&projected, &column);
    if (base::math::Length(projected) > 0.75f) {
        base::math::Normalize(projected);
        f32 score = base::math::Dot(dir, projected);
        if (score > *bestScore) {
            *bestScore = score;
            *bestValue = value;
            base::math::CopyMatrix(bestMatrix, m);
            return true;
        }
    }
    return false;
}
