// malloc unit (tools/tu_map.py unit 110): where two 2D segments meet. Crossing segments meet at a point;
// parallel ones overlap along the part of each that lies on the other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCachedSegment2D;

// The segment's normal (unscaled), as src/game/navmesh/CNavMesh/CNavMesh_CircleLeaf_l2803a4.cpp declares it.
struct UnkNavVertex_l27b144 {
    f32 x;
    f32 y;

    UnkNavVertex_l27b144(const UnkNavVertex_l27b144& other) : x(other.x), y(other.y) {}
};
struct UnkNavMeshSideSegment;
UnkNavVertex_l27b144 fn_7100126298(const UnkNavMeshSideSegment* seg);

struct UnkMeetContact {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};

static inline f32 LengthSq(const UnkSegment2D* seg) {
    return fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(const_cast<UnkSegment2D*>(seg)));
}

// Setting either end clears the cached length.
static inline void SetStart(UnkSegment2D* seg, const CVector2D& p) {
    seg->start.x = p.x;
    seg->start.y = p.y;
    seg->field_0x10 = -1.0f;
}

static inline void SetEnd(UnkSegment2D* seg, const CVector2D& p) {
    seg->end.x = p.x;
    seg->end.y = p.y;
    seg->field_0x10 = -1.0f;
}

static inline bool Contains(const UnkSegment2D* seg, const CVector2D& p) {
    return fn_7100125c64(seg, &p, false, 0.0f);
}

bool fn_710012c1b0(const UnkSegment2D* a, const UnkSegment2D* b, UnkSegment2D* out) {
    f32 dx = a->end.x - a->start.x;
    f32 dy = a->end.y - a->start.y;
    UnkNavVertex_l27b144 normal = fn_7100126298(reinterpret_cast<const UnkNavMeshSideSegment*>(b));
    f32 dot = dx * normal.x + dy * normal.y;
    if (dot + 0.001f >= 0.0f && dot - 0.001f <= 0.0f) {
        // Parallel: the longer segment holds the overlap's ends.
        bool a_longer = LengthSq(a) > LengthSq(b);
        const UnkSegment2D* longer = a_longer ? a : b;
        const UnkSegment2D* shorter = a_longer ? b : a;
        if (Contains(longer, shorter->start)) {
            SetStart(out, shorter->start);
            if (Contains(longer, shorter->end))
                SetEnd(out, shorter->end);
            else
                SetEnd(out, Contains(shorter, longer->start) ? longer->start : longer->end);
            return true;
        }
        if (Contains(longer, shorter->end)) {
            SetStart(out, shorter->end);
            SetEnd(out, Contains(shorter, longer->start) ? longer->start : longer->end);
            return true;
        }
        return false;
    }

    UnkMeetContact contact = {};
    if (!fn_710012be70(a, b, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
        return false;
    // Both ends at the crossing point (dropped to 2D).
    CVector2D point;
    fn_710007b430(&point, &contact.point);
    SetStart(out, point);
    fn_710007b430(&point, &contact.point);
    SetEnd(out, point);
    return true;
}
