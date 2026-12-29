// CAutsharpAIComponent unit (tools/tu_map.py unit 572): whether the way ahead is blocked: sweeps a segment
// along the facing direction (turned along a steep floor) through the collision tree, else asks the fallback
// check.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAutsharpAI_b0117.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutsharpAI_l3cb720;
bool fn_71003cb720(UnkAutsharpAI_l3cb720* self);

// The owner's movement: the floor segment it stands on at +0x9a0.
struct UnkMovement_l3cb4f8 {
    u8 pad_0x0[0x9a0];
    UnkSegment2D floor;  // 0x9a0
};

// ---- the collision-tree segment query ----

struct UnkSegmentHitQuery_l3cb4f8 {
    void** vtable;
    UnkBallHit_l5cf2e8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3cb4f8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3cb4f8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l3cb4f8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    // From a point to `step` past it.
    UnkHitSegment_l3cb4f8(const CVector2D& from, const CVector2D& step) {
        start.x = from.x;
        start.y = from.y;
        end.x = start.x + step.x;
        end.y = start.y + step.y;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
    UnkHitSegment_l3cb4f8& operator=(const UnkHitSegment_l3cb4f8& other) asm("fn_71001259f4");
};

// The x and y of `v`, scaled.
template <class V>
static inline CVector2D Scaled2D(const V& v, f32 s) {
    return CVector2D{v.x * s, v.y * s};
}

// The floor's normal, mirrored.
static inline CVector2D MirroredNormal(const UnkSegment2D* floor) {
    UnkVec2Result n = fn_7100125e78(floor);
    return CVector2D{-n.x, n.y};
}

bool fn_71003cb4f8(UnkAutsharpAI_b0117* self) {
    base::math::Vector3 pos = self->owner->xform.GetTranslation();
    // +0x14760 is the way the owner faces.
    UnkHitSegment_l3cb4f8 segment(CVector2D{pos.x, pos.y},
                                  Scaled2D(self->field_0x14760, self->owner->radius + 10.0f));

    UnkMovement_l3cb4f8* movement = static_cast<UnkMovement_l3cb4f8*>(self->owner->field_0x218);
    if (fn_71010cc3a4(movement) == 1) {
        UnkSegment2D* floor = &movement->floor;
        if (fn_7100125e78(floor).y >= 0.7f && fn_7100125e78(floor).y < 1.0f) {
            CVector2D direction = MirroredNormal(floor);
            base::math::Vector3 from = self->owner->xform.GetTranslation();
            segment = UnkHitSegment_l3cb4f8(CVector2D{from.x, from.y}, Scaled2D(direction, self->owner->radius + 50.0f));
        }
    }

    base::math::Vector3 origin = self->owner->xform.GetTranslation();
    UnkSegmentHitQuery_l3cb4f8 query(CVector3D{origin.x, origin.y, origin.z});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return true;
    return fn_71003cb720(reinterpret_cast<UnkAutsharpAI_l3cb720*>(self));
}
