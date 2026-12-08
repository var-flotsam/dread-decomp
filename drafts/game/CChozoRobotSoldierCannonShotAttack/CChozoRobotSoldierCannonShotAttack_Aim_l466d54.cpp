// CChozoRobotSoldierCannonShotAttack unit: finds the cannon angle that points best at a target, starting
// from the frame's own angle to it and stepping a degree at a time each way while the score improves.
// Names and layouts are placeholders.
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkCannonShotAim {
    u8 pad_0x0[0x8];
    const Matrix44* frame;  // 0x8: the frame fn_71004674d8 aims from
    CVector2D* field_0x10;
};

bool fn_71004672a8(UnkCannonShotAim* self, f32 value, f32* bestScore, f32* bestValue,
                   Matrix44* bestMatrix);

struct UnkCannonShotAimArgs {
    void* self;
    const Matrix44* frame;
    CVector2D* target;
};

// A point or direction, projected onto the plane.
static inline void Project(CVector2D* out, CVector3D v) {
    fn_710007b430(out, &v);
}

void fn_7100466d54(void* self, const Matrix44* frame, const CVector3D* target, f32* outAngle,
                   Matrix44* outMatrix) {
    f32 bestAngle = 0.0f;
    f32 bestScore;
    Matrix44 bestMatrix = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                            0.0f, 0.0f, 0.0f, 1.0f}};
    CVector2D target2D;
    fn_710007b430(&target2D, target);
    bestScore = -3.4028235e38f;

    // The frame's forward and side axes and its position, projected onto the plane.
    CVector2D forward;
    CVector2D side;
    CVector2D position;
    Project(&forward, {frame->m[2], frame->m[6], frame->m[10]});
    Project(&side, {frame->m[1], frame->m[5], frame->m[9]});
    Project(&position, {frame->m[3], frame->m[7], frame->m[11]});

    CVector2D dir = {target2D.x - position.x, target2D.y - position.y};
    f32 length = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        dir.x = dir.x * inv;
        dir.y = dir.y * inv;
    }

    f32 sideDot = dir.x * side.x + dir.y * side.y;
    f32 angle = acosf(dir.x * forward.x + dir.y * forward.y);
    if (sideDot < 0.0f)
        angle = -angle;
    f32 start = (s32)(f32)(angle * 180.0f / 3.141592653589793);

    UnkCannonShotAim aim;
    *reinterpret_cast<void**>(aim.pad_0x0) = self;
    aim.frame = frame;
    aim.field_0x10 = &target2D;

    f32 value = start;
    bool better;
    do {
        better = fn_71004672a8(&aim, value, &bestScore, &bestAngle, &bestMatrix);
        value += 1.0f;
    } while (better);
    do {
        start -= 1.0f;
    } while (fn_71004672a8(&aim, start, &bestScore, &bestAngle, &bestMatrix));

    *outAngle = bestAngle;
    base::math::CopyMatrix(outMatrix, bestMatrix);
}
