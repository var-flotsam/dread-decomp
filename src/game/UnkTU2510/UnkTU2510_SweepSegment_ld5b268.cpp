// Unit 2510: queries the collision tree along the segment between two 3D points (flattened to 2D)
// and, on a hit, gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A collision shape (0xc0 bytes) built from a segment and destroyed by fn_7100d69400.
struct UnkSegmentShape {
    u8 data[0xc0];
};

// The query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_ld5b268 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_ld5b268(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_ld5b268() { vtable = g_unk_7101a20ed8 + 2; }
};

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
        UnkSegmentQuery_ld5b268 query(*from);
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
