// UnkTU19: scores one candidate aim angle (wrapped to +-180 degrees) by how well the posed frame's x axis
// points at the target on the plane, keeping the best and second best. Names and layouts are placeholders.
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU23.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkAimBlendSpace_b8fb48;
struct UnkAimPose_b8fb48;

void fn_710000771c(UnkAimBlendSpace_b8fb48* blend, f32 time, UnkAimPose_b8fb48* pose);

struct UnkAimCandidate {
    UnkAimBlendSpace_b8fb48* blend;
    UnkAimPose_b8fb48* pose;
    const u64* boneId;
    const Matrix44* frame;
    const CVector2D* target;
};

static inline f32 Sign(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline CVector2D DirectionTo(const CVector2D& from, const CVector2D& to) {
    CVector2D dir = {to.x - from.x, to.y - from.y};
    f32 length = base::math::Length(dir);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        dir.x = dir.x * inv;
        dir.y = dir.y * inv;
    }
    return dir;
}

// A point reflected across the vertical line at axisX.
static inline CVector2D MirrorX(const CVector2D& point, f32 axisX) {
    return CVector2D{axisX + axisX - point.x, point.y};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100012450(UnkAimCandidate* self, f32 angle, f32* bestScore, f32* bestAngle, f32* secondScore,
                   f32* secondAngle, Matrix44* bestMatrix, bool mirror) {
    if (angle < -180.0f)
        angle += 360.0f;
    if (angle > 180.0f)
        angle -= 360.0f;

    fn_710000771c(self->blend, angle, self->pose);
    Matrix44* bone = fn_7100015508(self->pose, *self->boneId);
    const Matrix44& boneMatrix = bone ? *bone : g_unk_7101a1a680;
    Matrix44 m = fn_71000127c8(*self->frame, boneMatrix);
    const CVector2D* target = self->target;

    CVector3D column = {m.m[3], m.m[7], m.m[11]};
    CVector2D projected;
    fn_710007b430(&projected, &column);
    CVector2D dir = DirectionTo(projected, *target);

    column = {m.m[0], m.m[4], m.m[8]};
    fn_710007b430(&projected, &column);

    if (mirror && Sign(projected.x) != Sign(dir.x)) {
        CVector2D mirrored = MirrorX(*self->target, self->frame->m[3]);
        column = {m.m[3], m.m[7], m.m[11]};
        CVector2D pos;
        fn_710007b430(&pos, &column);
        dir = DirectionTo(pos, mirrored);
    }

    if (base::math::Length(projected) > 0.75f || mirror) {
        base::math::Normalize(projected);
        f32 score = base::math::Dot(dir, projected);
        if (score > *bestScore) {
            *secondScore = *bestScore;
            *secondAngle = *bestAngle;
            *bestScore = score;
            *bestAngle = angle;
            base::math::CopyMatrix(bestMatrix, m);
            return true;
        }
        if (score > *secondScore) {
            *secondScore = score;
            *secondAngle = angle;
        }
    }
    return false;
}
