// Unit 2510: queries the collision tree along the segment between two 3D points (flattened to 2D)
// and, on a hit, gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkHitObject_7101a20fa8.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkSegmentShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

static inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

struct UnkMtx44;
struct UnkShape;

bool fn_7100d5b268(UnkTree* tree, u32 mask, const CVector3D* from, const CVector3D* to, UnkHit_ld5b268* out_hit,
                   bool, bool) {
    UnkSegmentShape shape;
    {
        CVector2D start;
        fn_710007b430(&start, from);
        CVector2D end;
        fn_710007b430(&end, to);
        UnkSegment2D seg(start, end);
        fn_7100d693ac(&shape, &seg);
    }
    bool result;
    {
        UnkHitObject_7101a20fa8 query(*from);
        base::math::Matrix44 identity;
        SetIdentity(&identity);
        result = QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                               reinterpret_cast<const UnkMtx44*>(&identity), &query, 0);
        if (out_hit && result)
            *out_hit = query.hit;
    }
    fn_7100d69400(&shape);
    return result;
}
