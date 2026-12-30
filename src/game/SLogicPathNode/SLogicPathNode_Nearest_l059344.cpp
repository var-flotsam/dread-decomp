// SLogicPathNode unit (2657): the nearest point to p on one point list: the segment it lies on, the
// parameter along that segment and (optionally) the distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkPathPoints.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector3D;

struct UnkVec3_71001262e0;

// Squared distance from p to the segment a-b; closest point and parameter are optional.

void fn_7101059344(UnkPathPoints* self, const CVector3D* p, s32* segment, f32* t, f32* distance) {
    *segment = -1;
    *t = 0.0f;
    s32 last = self->points.count - 1;
    f32 best = 3.4028235e38f;
    for (s32 i = 0; i < last; ++i) {
        const CVector3D* a = self->points.data[i].vf_0x18();
        const CVector3D* b = self->points.data[i + 1].vf_0x18();
        CVector3D closest;
        closest.x = 0.0f;
        closest.y = 0.0f;
        closest.z = 0.0f;
        f32 d = fn_7100076640((const UnkVec3_71001262e0*)a, (const UnkVec3_71001262e0*)b,
                              (const UnkVec3_71001262e0*)p, (UnkVec3_71001262e0*)&closest, nullptr);
        if (d < best) {
            *segment = i;
            best = d;
            f32 length = Distance(*b, *a);
            *t = length > 1.1920929e-7f ? Distance(closest, *a) / length : 0.0f;
        }
    }
    if (distance)
        *distance = best;
}
