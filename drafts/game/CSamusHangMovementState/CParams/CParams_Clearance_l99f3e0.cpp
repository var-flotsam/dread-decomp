// CSamusHangMovementState::CParams unit: probes the collision tree with segments above a hang point
// and in front of it to tell whether there is room to climb. Names and layouts are placeholders.

#include "types.h"
#include "base/math/CVector.h"
#include "game/UnkTU2510.h"

using base::math::CVector2D;
using base::math::CVector3D;

namespace {

// A segment query: start, end and the vector between them.
struct UnkProbeSegment {
    CVector2D from;
    CVector2D to;
    CVector2D delta;

    UnkProbeSegment(const CVector2D& start, f32 dx, f32 dy) {
        from.x = start.x;
        from.y = start.y;
        to.x = start.x + dx;
        to.y = start.y + dy;
        delta.x = to.x - start.x;
        delta.y = to.y - start.y;
    }

    // From start, a given length against the facing of a surface normal.
    UnkProbeSegment(const CVector2D& start, const CVector3D& normal, f32 length) {
        CVector3D back;
        back.x = -normal.x;
        back.y = -normal.y;
        back.z = -normal.z;
        CVector2D dir;
        fn_710007b430(&dir, &back);
        from.x = start.x;
        from.y = start.y;
        to.x = dir.x * length + start.x;
        to.y = dir.y * length + start.y;
        delta.x = to.x - start.x;
        delta.y = to.y - start.y;
    }
};

inline bool Hits(UnkTree* tree, const u32* mask, const UnkProbeSegment& segment) {
    return fn_7100d5c518(tree, *mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
}

}  // namespace

bool fn_710099f3e0(UnkTree* tree, const u32* mask, const CVector2D* pos, const CVector3D* normal) {
    UnkProbeSegment up(*pos, 0.0f, 50.0f);
    if (Hits(tree, mask, up))
        return false;

    UnkProbeSegment reach(up.to, *normal, 100.0f);
    if (Hits(tree, mask, reach))
        return false;

    return Hits(tree, mask, UnkProbeSegment(reach.to, 0.0f, 50.1f)) ||
           Hits(tree, mask, UnkProbeSegment(*pos, 0.0f, 100.1f));
}
