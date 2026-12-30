// Squared distance from a 2D point to a 2D segment, through the 3D version (z = 0); optionally
// returns the closest point (x and y) and the segment parameter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3_71001262e0.h"
#include "types.h"

using base::math::CVector2D;

// Squared distance from p to the segment a-b; closest point and parameter are optional.

struct UnkSegment2D_71001262e0 {
    CVector2D start;
    CVector2D end;
};

f32 fn_71001262e0(const UnkSegment2D_71001262e0* seg, const CVector2D* p, CVector2D* closest, f32* t) {
    if (closest) {
        UnkVec3_71001262e0 c(0.0f, 0.0f, 0.0f);
        UnkVec3_71001262e0 a(seg->start);
        UnkVec3_71001262e0 b(seg->end);
        UnkVec3_71001262e0 q(*p);
        f32 d = fn_7100076640(&a, &b, &q, &c, t);
        closest->x = c.x;
        closest->y = c.y;
        return d;
    }
    UnkVec3_71001262e0 a(seg->start);
    UnkVec3_71001262e0 b(seg->end);
    UnkVec3_71001262e0 q(*p);
    return fn_7100076640(&a, &b, &q, nullptr, t);
}
