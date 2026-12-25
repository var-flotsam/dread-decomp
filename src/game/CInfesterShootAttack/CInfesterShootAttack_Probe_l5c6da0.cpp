// CInfesterShootAttack's unit: whether a circle of radius 38 at the Infester AI component's muzzle, swept 38
// units back along the owner's facing, hits the collision tree.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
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

// A reference to a counted object, released when the count drops to zero.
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

struct UnkSweepQuery_l5c6da0 {
    void** vtable;
    UnkCollisionHit_l5c6da0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSweepQuery_l5c6da0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSweepQuery_l5c6da0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The Infester AI component: the muzzle's offset from the owner, its x apart from the other two.
struct UnkInfesterAI_l5c6da0 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x146e4 - 0x8];
    f32 muzzle_x;         // 0x146e4
    CVector2D muzzle_yz;  // 0x146e8

    CVector3D Muzzle() const { return CVector3D{muzzle_x, muzzle_yz.x, muzzle_yz.y}; }
};
static_assert(sizeof(UnkInfesterAI_l5c6da0) == 0x146f0, "layout");

struct UnkInfesterShootAttack_l5c6da0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71005c6da0(UnkInfesterShootAttack_l5c6da0* self) {
    auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678())) {
        const f32 radius = 38.0f;
        const CVector3D muzzle = static_cast<UnkInfesterAI_l5c6da0*>(ai)->Muzzle();
        const CVector3D pos = muzzle + Position(self->owner);

        UnkLavaDropsShape_A2_b71 shape(g_unk_710164a100, radius);
        Matrix44 xf = {};
        xf.m[15] = 1.0f;
        xf.m[10] = 1.0f;
        xf.m[5] = 1.0f;
        xf.m[0] = 1.0f;
        xf.m[3] = pos.x;
        xf.m[7] = pos.y;
        xf.m[11] = pos.z;

        const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38));
        const CVector3D facing{m.m[2], m.m[6], m.m[10]};
        const CVector3D behind = pos - facing * radius;
        UnkSweepQuery_l5c6da0 query(Position(self->owner));
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        CVector2D step;
        {
            const CVector3D delta = behind - pos;
            fn_710007b430(&step, &delta);
        }
        if (SweepShapeAgainstCollisionTree(tree, 0x80409, reinterpret_cast<UnkShape*>(&shape),
                                           reinterpret_cast<const UnkMtx44*>(&xf),
                                           reinterpret_cast<const Vec2*>(&step), &query, false))
            return true;
    }
    return false;
}
