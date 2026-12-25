// CShakernautAIComponent unit: scores a candidate aiming angle by how well the transform it gives
// faces the owner's position, keeping the best one.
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

UnkAimMatrix fn_71006b011c(UnkShakernautAim* self, void* owner, f32 angle);

static inline f32 Length2D(const CVector2D& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

bool fn_71006afec0(UnkShakernautAim* self, f32 angle, f32* bestScore, f32* bestAngle,
                   UnkAimMatrix* bestMatrix, bool* inRange) {
    *inRange = !(angle < -45.0f) && !(angle > 90.0f);

    UnkAimMatrix matrix = fn_71006b011c(self, self->field_0x8, angle);
    const CVector2D* target = self->field_0x10;

    CVector3D column = {matrix.m[3], matrix.m[7], matrix.m[11]};
    CVector2D dir;
    fn_710007b430(&dir, &column);

    CVector2D toTarget;
    toTarget.x = target->x - dir.x;
    toTarget.y = target->y - dir.y;
    f32 len = Length2D(toTarget);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        toTarget.x *= inv;
        toTarget.y *= inv;
    }

    column = {matrix.m[0], matrix.m[4], matrix.m[8]};
    fn_710007b430(&dir, &column);
    if (!(Length2D(dir) > 0.75f))
        return false;

    f32 dirLen = Length2D(dir);
    if (dirLen != 0.0f) {
        dir.x /= dirLen;
        dir.y /= dirLen;
    }

    f32 score = toTarget.x * dir.x + toTarget.y * dir.y;
    if (!(score > *bestScore))
        return false;

    *bestScore = score;
    *bestAngle = angle;
    *bestMatrix = matrix;
    return true;
}
