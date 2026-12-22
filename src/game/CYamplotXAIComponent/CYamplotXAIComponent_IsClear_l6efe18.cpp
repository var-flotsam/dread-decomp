// CYamplotXAIComponent's unit: whether the owner's collision object is clear of the world: a 2D box shape
// from the object's bounds, placed at its position, overlaps nothing. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_717270c498;

struct UnkBox2D {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

struct UnkBox3_l6efe18 {
    CVector3D min;
    CVector3D max;
};

struct UnkBounds_l6efe18 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBox3_l6efe18 vf_0x28(const void* arg);
    u64 field_0x8;
};

struct UnkBoundsObject_l6efe18 {
    u8 pad_0x0[0x158];
    UnkBounds_l6efe18* field_0x158;

    UnkBox3_l6efe18 Bounds() { return field_0x158->vf_0x28(&field_0x158->field_0x8); }
};

struct UnkCollisionShape {
    u8 data[0xc0];
};
void fn_7100d5e260(UnkCollisionShape* shape, const base::math::Matrix44* xf, const UnkBox2D* box);

struct UnkOwnerSub_l6efe18 {
    u8 pad_0x0[0x3c8];
    u32 field_0x3c8;
};

struct UnkOwner_l6efe18 {
    u8 pad_0x0[0x218];
    UnkOwnerSub_l6efe18* field_0x218;
    u8 pad_0x220[0x80];
    UnkCollisionContainer* field_0x2a0;
};

struct UnkYamplotX_l6f0cc4;

// The part of it this test reads.
struct UnkYamplot_l6efe18 {
    u8 pad_0x0[0x30];
    UnkOwner_l6efe18* owner;
};

inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

bool fn_71006efe18(UnkYamplotX_l6f0cc4* yamplot) {
    const auto* self = reinterpret_cast<const UnkYamplot_l6efe18*>(yamplot);
    UnkCollisionContainer* container = self->owner->field_0x2a0;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkCollisionObject* object = fn_71008640a4(container, &g_unk_717270c498);
    base::math::Matrix44 placement;
    SetIdentity(&placement);
    {
        const base::math::Matrix44 at = fn_7100d36a2c(reinterpret_cast<UnkShape*>(object));
        placement.m[3] = at.m[3];
        placement.m[7] = at.m[7];
        placement.m[11] = at.m[11];
    }
    UnkBoundsObject_l6efe18* bounded = reinterpret_cast<UnkBoundsObject_l6efe18*>(object);
    UnkBox2D box;
    {
        CVector2D lo;
        CVector2D hi;
        const UnkBox3_l6efe18 first = bounded->Bounds();
        fn_710007b430(&lo, &first.min);
        const UnkBox3_l6efe18 second = bounded->Bounds();
        fn_710007b430(&hi, &second.max);
        box.min_x = lo.x;
        box.min_y = lo.y;
        box.max_x = hi.x;
        box.max_y = hi.y;
    }
    UnkCollisionShape shape;
    fn_7100d5e260(&shape, &placement, &box);
    const u32 mask = self->owner->field_0x218->field_0x3c8;
    base::math::Matrix44 identity;
    SetIdentity(&identity);
    const bool clear = !QueryCollisionTreeForTransformedShapeOverlaps(
        tree, mask, reinterpret_cast<UnkShape*>(&shape),
        reinterpret_cast<const UnkMtx44*>(&identity), nullptr, 0);
    fn_7100d5e2c8(&shape);
    return clear;
}
