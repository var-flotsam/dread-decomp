// malloc unit: closest points between two bounded lines in the plane (each a unit direction and a
// half-length, the second offset from the first): the two parameters, the two points and the gap
// between them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector2D;

// The closest point on one line.
struct UnkLinePoint_7100126418 {
    CVector2D position;
};

// Clamps value to [-limit, limit].
static inline void ClampToRange(f32& value, f32 limit) {
    if (value < -limit)
        value = -limit;
    else if (value > limit)
        value = limit;
}

void fn_7100126418(CVector2D* gap, UnkLinePoint_7100126418* pointA, UnkLinePoint_7100126418* pointB, f32* sA, f32* sB,
                   const CVector2D* offset, const CVector2D* dirA, const CVector2D* dirB, f32 halfA, f32 halfB) {
    f32 cosine = Dot(*dirA, *dirB);
    f32 projA = Dot(*dirA, *offset);
    f32 projB = Dot(*dirB, *offset);
    f32 det = 1.0f - cosine * cosine;
    if (det == 0.0f) {
        *sA = 0.0f;
    } else {
        *sA = (projA - cosine * projB) / det;
        ClampToRange(*sA, halfA);
    }
    *sB = cosine * *sA - projB;
    if (*sB < -halfB) {
        *sB = -halfB;
        *sA = cosine * *sB + projA;
        ClampToRange(*sA, halfA);
    } else if (*sB > halfB) {
        *sB = halfB;
        *sA = cosine * *sB + projA;
        ClampToRange(*sA, halfA);
    }
    pointA->position = *dirA * *sA;
    pointB->position = *dirB * *sB;
    *gap = *offset - pointA->position + pointB->position;
}
