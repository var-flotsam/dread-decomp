// CSamusHangMovementState::CParams unit: probes the collision tree with segments above a hang point
// and behind the surface to tell whether there is room to climb.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

namespace {

// A segment query: start, end and the vector between them.
struct UnkHangSegment_l99f3e0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHangSegment_l99f3e0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A vector projected onto the plane.
struct UnkHangPoint2D_l99f3e0 : CVector2D {
    explicit UnkHangPoint2D_l99f3e0(const CVector3D& v) { fn_710007b430(this, &v); }
};

inline bool Hits(UnkTree* tree, const u32& mask, const UnkHangSegment_l99f3e0& segment) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
}

}  // namespace

bool fn_710099f3e0(UnkTree* tree, const u32* mask, const CVector2D* pos, const CVector3D* normal) {
    UnkHangSegment_l99f3e0 up(*pos, *pos + CVector2D{0.0f, 50.0f});
    if (Hits(tree, *mask, up))
        return false;

    const CVector2D top = up.end;
    UnkHangSegment_l99f3e0 reach(top, UnkHangPoint2D_l99f3e0(-*normal) * 100.0f + top);
    if (Hits(tree, *mask, reach))
        return false;

    const CVector2D corner = reach.end;
    if (Hits(tree, *mask, UnkHangSegment_l99f3e0(corner, corner + CVector2D{0.0f, 50.1f})) ||
        Hits(tree, *mask, UnkHangSegment_l99f3e0(*pos, *pos + CVector2D{0.0f, 100.1f})))
        return true;
    return false;
}
