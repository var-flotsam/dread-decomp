// Unit 2509 (collision contacts): a polygon collection against a circle placed in its frame: first the
// collection's own query, then, when that finds nothing, each polygon by itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCircle2D.h"
#include "game/UnkCollisionPolygonList.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkSinkHolder_7101aa8870.h"
#include "game/UnkTU107.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkPolygonCollectionOf.h"
#include "types.h"

struct UnkShapeTester_A5_b68;
struct UnkShape;
struct UnkShape10;
struct UnkLocalQuery;
struct UnkEntry;
struct UnkCapsule2D;

inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

static inline UnkColliderResult MakeContact(u32 value) {
    UnkColliderResult c;
    c.bits = value;
    return c;
}

static inline base::math::Vector3 ToVec3(const UnkPoint2D_d52bd0& p) {
    return base::math::Vector3(p.x, p.y, 0.0f);
}

struct UnkCircleShape_d5283c {
    u8 pad_0x0[0xa8];
    f32 radius;  // 0xa8
};

inline bool CircleHolds_d5283c(const UnkCircle2D* circle, const UnkPoint2D_d52bd0& point) {
    UnkPoint2D_d52bd0 p = point;
    return fn_710010f838(circle, reinterpret_cast<const UnkCapsule2D*>(&p), 0.0f);
}

UnkColliderResult fn_7100d64088(UnkShape10* self, const UnkCircle2D* circle, UnkLocalQuery* query, bool flag);

UnkColliderResult fn_7100d5283c(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u16 options) {
    auto* collection = reinterpret_cast<UnkPolygonCollectionOf<UnkCollisionPolygon>*>(a);
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkColliderResult result = NoContact();

    const f32 ax = xa->m[0][3], ay = xa->m[1][3];
    const f32 dx = xb->m[0][3] - ax, dy = xb->m[1][3] - ay;
    UnkCircle2D circle = {0.0f, 0.0f, reinterpret_cast<const UnkCircleShape_d5283c*>(b)->radius};
    circle.x += dx;
    circle.y += dy;

    base::math::Vector3 origin = xa->GetTranslation();
    origin.z = (origin.z + xb->GetTranslation().z) * 0.5f;
    // The query the collection runs for a shape placed in its frame.
    UnkSinkHolder_7101aa8870 query(origin, options, &collection->polygons, static_cast<UnkContactSink*>(sink));
    result = fn_7100d64088(reinterpret_cast<UnkShape10*>(collection), &circle, reinterpret_cast<UnkLocalQuery*>(&query),
                           false);
    if (!(options & 1) && !(result.bits & 3)) {
        u32 index = 0;
        for (UnkCollisionPolygon* poly = collection->polygons.begin(); poly != collection->polygons.end();
             ++poly, ++index) {
            if (CircleHolds_d5283c(&circle, *poly->points)) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = ToVec3(*poly->points) + origin;
                // Which polygon: its index in the high half.
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
            } else if (collection->field_0x98 && poly->field_0x2c &&
                       fn_7100116de0(reinterpret_cast<UnkEntry*>(poly), &circle, 1, 1, 1.0f)) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = ToVec3(UnkPoint2D_d52bd0(circle.x, circle.y)) + origin;
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
                break;
            }
        }
    }
    return result;
}
