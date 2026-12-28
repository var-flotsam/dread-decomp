// UnkTU19: finds the aim angle that points a posed frame best at a target: starts from the frame's own
// angle to it (unless mirrored), steps a degree each way while the score improves, then refines with a
// tenth of the gap between the two best.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/animation/UnkSkeletonTransformerMember_b49a1.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU19.h"
#include "game/UnkTU23.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkAimBlendSpace_b8fb48;
struct UnkAimPose_b8fb48;

struct UnkAimCandidate {
    UnkAimBlendSpace_b8fb48* blend;
    UnkAimPose_b8fb48* pose;
    const u64* boneId;
    const Matrix44* frame;
    const CVector2D* target;
};

bool fn_7100012450(UnkAimCandidate* self, f32 angle, f32* bestScore, f32* bestAngle, f32* secondScore,
                   f32* secondAngle, Matrix44* bestMatrix, bool mirror);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71000121b0(UnkAimBlendSpace_b8fb48* blend, f32* angleInOut, const Matrix44*, const Matrix44* frame,
                   const u64* boneId, const CVector3D* targetPos, bool mirror) {
    f32 bestAngle;
    f32 secondAngle;
    f32 start = *angleInOut;
    Matrix44 best;
    for (s32 i = 0; i < 16; i++)
        best.m[i] = 0.0f;
    best.m[15] = 1.0f;
    best.m[10] = 1.0f;
    best.m[5] = 1.0f;
    best.m[0] = 1.0f;
    bestAngle = 0.0f;
    secondAngle = 0.0f;

    CVector2D target;
    fn_710007b430(&target, targetPos);

    UnkSkeletonTransformerMember_b49a1 pose(0);
    fn_71000152b8(&pose, *boneId);

    f32 bestScore = -3.4028235e38f;
    f32 secondScore = -3.4028235e38f;

    CVector2D forward;
    CVector2D side;
    CVector2D pos;
    {
        CVector3D column;
        column = {frame->m[2], frame->m[6], frame->m[10]};
        fn_710007b430(&forward, &column);
        column = {frame->m[1], frame->m[5], frame->m[9]};
        fn_710007b430(&side, &column);
        column = {frame->m[3], frame->m[7], frame->m[11]};
        fn_710007b430(&pos, &column);
    }

    CVector2D dir;
    dir.x = target.x - pos.x;
    dir.y = target.y - pos.y;
    f32 len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
    }

    if (!mirror) {
        f32 forwardDot = dir.x * forward.x + dir.y * forward.y;
        f32 sideDot = dir.x * side.x + dir.y * side.y;
        f32 a = acosf(forwardDot);
        if (sideDot < 0.0f)
            a = -a;
        f32 degrees = a * 180.0f / 3.141592653589793;
        start = (s32)degrees;
    }

    UnkAimCandidate aim;
    aim.blend = blend;
    aim.pose = reinterpret_cast<UnkAimPose_b8fb48*>(&pose);
    aim.boneId = boneId;
    aim.frame = frame;
    aim.target = &target;

    f32 a = start;
    bool improved;
    do {
        improved = fn_7100012450(&aim, a, &bestScore, &bestAngle, &secondScore, &secondAngle, &best, mirror);
        a += 1.0f;
    } while (improved);
    a = start;
    do {
        a -= 1.0f;
    } while (fn_7100012450(&aim, a, &bestScore, &bestAngle, &secondScore, &secondAngle, &best, mirror));

    f32 step = (secondAngle - bestAngle) * 0.1f;
    a = bestAngle;
    do {
        a += step;
    } while (fn_7100012450(&aim, a, &bestScore, &bestAngle, &secondScore, &secondAngle, &best, mirror));

    *angleInOut = bestAngle;
    fn_7100014e88(&pose);
}
