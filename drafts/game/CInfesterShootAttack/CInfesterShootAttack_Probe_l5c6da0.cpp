// CInfesterShootAttack's unit: whether a circle of radius 38 placed at the Infester AI component's offset from
// the owner, swept 38 units back along the owner's facing, hits the collision tree. Names and layouts are
// placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a100[];

struct UnkHitRef_l5c6da0 {
    base::RefCounted* ptr;

    UnkHitRef_l5c6da0() : ptr(nullptr) {}
    ~UnkHitRef_l5c6da0() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l5c6da0 {
    f32 x, y, z;
    UnkHitVec_l5c6da0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l5c6da0 {
    UnkHitRef_l5c6da0 object;
    UnkHitRef_l5c6da0 field_0x8;
    s32 id;
    UnkHitVec_l5c6da0 point;
    UnkHitVec_l5c6da0 field_0x20;
    UnkHitVec_l5c6da0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l5c6da0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkHitQuery_l5c6da0 {
    void** vtable;
    UnkCollisionHit_l5c6da0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkHitQuery_l5c6da0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_l5c6da0() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkInfesterAI_l5c6da0 {
    u8 pad_0x0[0x146e4];
    CVector3D muzzle;  // 0x146e4
};

struct UnkInfesterShootAttack_l5c6da0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

bool fn_71005c6da0(UnkInfesterShootAttack_l5c6da0* self) {
    auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678()))
        return false;
    UnkInfesterAI_l5c6da0* infester = reinterpret_cast<UnkInfesterAI_l5c6da0*>(ai);

    UnkActor* owner = self->owner;
    f32 x = infester->muzzle.x + owner->field_0x44;
    f32 y = infester->muzzle.y + owner->field_0x54;
    f32 z = infester->muzzle.z + owner->field_0x64;
    const f32 radius = 38.0f;

    UnkLavaDropsShape_A2_b71 shape(g_unk_710164a100, radius);
    Matrix44 xf;
    xf.m[1] = 0.0f;
    xf.m[2] = 0.0f;
    xf.m[3] = 0.0f;
    xf.m[4] = 0.0f;
    xf.m[6] = 0.0f;
    xf.m[7] = 0.0f;
    xf.m[8] = 0.0f;
    xf.m[9] = 0.0f;
    xf.m[11] = 0.0f;
    xf.m[12] = 0.0f;
    xf.m[13] = 0.0f;
    xf.m[14] = 0.0f;
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    xf.m[3] = x;
    xf.m[7] = y;
    xf.m[11] = z;

    const Matrix44& facing = fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38));
    owner = self->owner;
    UnkHitQuery_l5c6da0 query(CVector3D{owner->field_0x44, owner->field_0x54, owner->field_0x64});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    CVector3D delta;
    delta.x = (x - facing.m[2] * radius) - x;
    delta.y = (y - facing.m[6] * radius) - y;
    delta.z = (z - facing.m[10] * radius) - z;
    CVector2D delta2;
    fn_710007b430(&delta2, &delta);
    if (SweepShapeAgainstCollisionTree(tree, 0x80409, reinterpret_cast<UnkShape*>(&shape),
                                       reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta2),
                                       &query, false))
        return true;
    return false;
}
