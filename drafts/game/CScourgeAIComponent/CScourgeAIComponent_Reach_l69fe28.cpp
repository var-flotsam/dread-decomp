// CScourgeAIComponent's unit (tools/tu_map.py): casts a circle as wide as `width` from `origin` along
// `dir` turned by `angle` degrees (towards `ref`'s side) through the collision tree and writes how far
// it gets (-1 when it cannot be cast). Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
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
    CVector2D center;
    f32 radius;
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
    return fn_710009d50c(cls, reinterpret_cast<const base::reflection::CType*>(g_unk_7172704f50)) ? component : nullptr;
}

bool fn_710069fe28(UnkScourgeAI_l69fe28* self, const CVector3D* origin, f32 angle, f32 length, f32 width,
                   const CVector3D* dir, const CVector3D* ref, u32 mask, UnkScourgeHits_l69fe28* hits, f32* out) {
    *out = -1.0f;
    ReflectedObject* ai = ScourgeAI_l69fe28(static_cast<ReflectedObject*>(self->owner->field_0x240));
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (!sub || !ai)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(sub->field_0x820);
    if (!tree || !self->owner->field_0x218)
        return false;

    f32 cross = dir->x * ref->y - dir->y * ref->x;
    UnkVec2Result r = Turned_l69fe28(dir, cross, angle);
    CVector2D p;
    fn_710007b430(&p, origin);
    f32 radius = width * 0.5f;
    UnkCircleShape_l69fe28 shape(UnkCircle_l69fe28{p, radius});
    f32 reach = radius;
    bool found = QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                               reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), hits, 0);
    if (!found) {
        f32 travel = length - radius;
        CVector2D delta;
        delta.x = travel * r.x;
        delta.y = travel * r.y;
        found = SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                               reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                               reinterpret_cast<const Vec2*>(&delta), hits, false);
        if (found)
            reach = radius + travel * hits->fraction;
    }
    if (found)
        *out = reach;
    return found;
}
