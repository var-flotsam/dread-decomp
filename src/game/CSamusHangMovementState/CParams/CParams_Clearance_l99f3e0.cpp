// CSamusHangMovementState::CParams unit: probes the collision tree with segments above a hang point
// and behind the surface to tell whether there is room to climb.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkProjected2D.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

namespace {

static inline bool Hits(UnkTree* tree, const u32& mask, const UnkHitSegment2D& segment) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
}

}  // namespace

bool fn_710099f3e0(UnkTree* tree, const u32* mask, const CVector2D* pos, const CVector3D* normal) {
    UnkHitSegment2D up(*pos, *pos + CVector2D{0.0f, 50.0f});
    if (Hits(tree, *mask, up))
        return false;

    const CVector2D top = up.end;
    UnkHitSegment2D reach(top, UnkProjected2D(-*normal) * 100.0f + top);
    if (Hits(tree, *mask, reach))
        return false;

    const CVector2D corner = reach.end;
    if (Hits(tree, *mask, UnkHitSegment2D(corner, corner + CVector2D{0.0f, 50.1f})) ||
        Hits(tree, *mask, UnkHitSegment2D(*pos, *pos + CVector2D{0.0f, 100.1f})))
        return true;
    return false;
}
