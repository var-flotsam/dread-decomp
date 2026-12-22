// CScourgeAIComponent's unit: casts a circle as wide as `width` from `pos` along `forward` turned by `angle`
// degrees (towards `up`'s side) through the collision tree and writes how far it gets (-1 when it cannot
// be cast). Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScourgeAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// CScourgeAIComponent's class object, which its refl_GetClass returns (reached PC-relative).
extern char g_unk_7172704f50[] __attribute__((visibility("hidden")));

struct UnkScourgeAI_l69fe28 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// The hits of a query; the sweep leaves the fraction of the way it got at +0x40.
struct UnkScourgeHits_l69fe28 {
    u8 pad_0x0[0x40];
    f32 fraction;  // 0x40
};

// A circle: its centre and radius.
struct UnkCircle_l69fe28 {
    UnkVec2Result center;
    f32 radius;

    UnkCircle_l69fe28(const UnkVec2Result& c, f32 r) : center(c), radius(r) {}
};

struct UnkCircleShape_l69fe28;
void fn_7100d616fc(UnkCircleShape_l69fe28* self, const UnkCircle_l69fe28* circle);

struct UnkCircleShape_l69fe28 {
    u8 body[0xb0];

    explicit UnkCircleShape_l69fe28(const UnkCircle_l69fe28& circle) { fn_7100d616fc(this, &circle); }
    ~UnkCircleShape_l69fe28() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

// `dir` in the plane, turned by `degrees` (the other way when `cross` is negative).
inline UnkVec2Result Turned_l69fe28(const CVector3D* dir, f32 cross, f32 degrees) {
    CVector2D flat;
    fn_710007b430(&flat, dir);
    f32 sign = cross < 0.0f ? -1.0f : 1.0f;
    return RotateVec2ByAngle(reinterpret_cast<const UnkVec2Result&>(flat), sign * degrees * 0.017453292f);
}

// The component when it is a CScourgeAIComponent, else null.
inline ReflectedObject* ScourgeAI_l69fe28(ReflectedObject* component) {
    if (!component)
        return nullptr;
    const base::reflection::CType* cls = component->refl_GetDynamicClass();
    fn_710069ef44();
    bool is_scourge = fn_710009d50c(cls, reinterpret_cast<const base::reflection::CType*>(g_unk_7172704f50));
    return is_scourge ? component : nullptr;
}

// Whether the shape hits something when it moves by `delta`.
inline bool SweepBy_l69fe28(UnkTree* tree, u32 mask, UnkCircleShape_l69fe28* shape, const CVector2D& delta,
                            UnkScourgeHits_l69fe28* hits) {
    return SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                          reinterpret_cast<const Vec2*>(&delta), hits, false);
}

// Moves the shape `travel` along `heading`; when it hits something, adds the way it got to `reach`.
inline bool Sweep_l69fe28(UnkTree* tree, u32 mask, UnkCircleShape_l69fe28* shape, const UnkVec2Result& heading, f32 travel,
                          UnkScourgeHits_l69fe28* hits, f32& reach) {
    if (!SweepBy_l69fe28(tree, mask, shape, CVector2D{travel * heading.x, travel * heading.y}, hits))
        return false;
    reach = reach + travel * hits->fraction;
    return true;
}

bool fn_710069fe28(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const Vector3* pos,
                   const Vector3* forward, const Vector3* up, u32 mask, UnkProbeQuery_l6a01f8* query, f32* distance,
                   bool flag) {
    *distance = -1.0f;
    auto* component = reinterpret_cast<UnkScourgeAI_l69fe28*>(self);
    auto* hits = reinterpret_cast<UnkScourgeHits_l69fe28*>(query);
    ReflectedObject* ai = ScourgeAI_l69fe28(static_cast<ReflectedObject*>(component->owner->field_0x240));
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (!sub)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(sub->field_0x820);
    if (ai && tree) {
        if (!component->owner->field_0x218)
            return false;

        const f32 forward_y = forward->y;
        f32 cross = up->y * forward->x - forward_y * up->x;
        UnkVec2Result heading = Turned_l69fe28(reinterpret_cast<const CVector3D*>(forward), cross, angle);
        CVector2D center;
        fn_710007b430(&center, reinterpret_cast<const CVector3D*>(pos));
        f32 reach = width * 0.5f;
        UnkCircleShape_l69fe28 shape(UnkCircle_l69fe28(reinterpret_cast<const UnkVec2Result&>(center), reach));
        bool found = false;
        if (QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), hits, 0) ||
            Sweep_l69fe28(tree, mask, &shape, heading, range - reach, hits, reach)) {
            *distance = reach;
            found = true;
        }
        return found;
    }
    return false;
}
