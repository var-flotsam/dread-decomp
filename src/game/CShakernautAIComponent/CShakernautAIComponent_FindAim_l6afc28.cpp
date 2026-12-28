// CShakernautAIComponent unit: turns the target position into a starting angle relative to the
// frame, then steps the angle up and down while fn_71006afec0 keeps improving the aim.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"
#include "base/math/CVector.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAimMatrix {
    f32 m[16];

    UnkAimMatrix& operator=(const UnkAimMatrix& other) {
        for (s32 i = 0; i < 16; i++)
            m[i] = other.m[i];
        return *this;
    }
};

struct UnkShakernautAim {
    void* field_0x0;
    void* field_0x8;
    CVector2D* field_0x10;
};

bool fn_71006afec0(UnkShakernautAim* self, f32 angle, f32* bestScore, f32* bestAngle,
                   UnkAimMatrix* bestMatrix, bool* inRange);

void fn_71006afc28(void* self, const UnkAimMatrix* frame, const CVector3D* targetPos, f32* outAngle,
                   UnkAimMatrix* outMatrix, bool* inRange) {
    f32 bestAngle = 0.0f;
    UnkAimMatrix best;
    for (s32 i = 0; i < 16; i++)
        best.m[i] = 0.0f;
    best.m[15] = 1.0f;
    best.m[10] = 1.0f;
    best.m[5] = 1.0f;
    best.m[0] = 1.0f;

    CVector2D target;
    fn_710007b430(&target, targetPos);
    f32 bestScore = -3.4028235e38f;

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

    f32 forwardDot = dir.x * forward.x + dir.y * forward.y;
    f32 sideDot = dir.x * side.x + dir.y * side.y;
    f32 angle = acosf(forwardDot);
    if (sideDot < 0.0f)
        angle = -angle;
    f32 degrees = angle * 180.0f / 3.141592653589793;
    f32 start = (s32)degrees;

    UnkShakernautAim aim;
    aim.field_0x0 = self;
    aim.field_0x8 = (void*)frame;
    aim.field_0x10 = &target;

    f32 a = start;
    bool improved;
    do {
        improved = fn_71006afec0(&aim, a, &bestScore, &bestAngle, &best, inRange);
        a += 1.0f;
    } while (improved);
    a = start;
    do {
        a -= 1.0f;
    } while (fn_71006afec0(&aim, a, &bestScore, &bestAngle, &best, inRange));

    *outAngle = bestAngle;
    *outMatrix = best;
}
