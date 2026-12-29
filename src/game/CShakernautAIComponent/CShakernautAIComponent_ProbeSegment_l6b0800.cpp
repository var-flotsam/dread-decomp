// CShakernautAIComponent: tests a segment from a point's plane projection along a stored 2D direction,
// 4000 units long, against the collision tree with mask 0x20.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkProjected2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkShakernautAI_l6a6eac.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkProbeQuery_l6b0800 {
    void** vtable;
    UnkBallHit_l5cf2e8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkProbeQuery_l6b0800(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l6b0800() { vtable = g_unk_7101a20ed8 + 2; }
};

// The point a distance away from another along a direction.
inline CVector2D PointAlong_l6b0800(const CVector2D& from, CVector2D direction, f32 distance) {
    return direction * distance + from;
}

bool fn_71006b0800(UnkShakernautAI_l6a6eac* ai, Vector3 point) {
    const CVector3D* pos = reinterpret_cast<const CVector3D*>(&point);
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    CVector2D from;
    UnkProbeQuery_l6b0800 query(*pos);
    fn_710007b430(&from, pos);
    UnkHitSegment2D segment(
        from, PointAlong_l6b0800(UnkProjected2D(*pos), ai->facing, 4000.0f));
    return fn_7100d5c518(tree, 0x20, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
