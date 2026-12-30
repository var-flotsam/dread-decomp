// Unit 2523 (CEntity's unit): the point on the ground below an entity (or below a given point), found by
// casting a segment 2000 units down and lifted by the entity's standing height.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharacterMovement.h"
#include "game/UnkBox3.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitObject_7101a20fa8.h"
#include "game/UnkModelUpdater_l171a08.h"
#include "game/UnkSegmentShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A position returned through x8: its copy constructor is not trivial.
struct UnkGroundPoint : CVector3D {
    UnkGroundPoint(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    UnkGroundPoint(const UnkGroundPoint& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};

static inline base::math::Matrix44 Identity() {
    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

struct UnkMtx44;
struct UnkShape;

// Whether the shape, placed by `transform`, meets anything of the tree that `mask` selects.
static inline bool QueryTree(UnkTree* tree, u32 mask, UnkSegmentShape* shape, const base::math::Matrix44& transform,
                             UnkHitObject_7101a20fa8* query) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                                         reinterpret_cast<const UnkMtx44*>(&transform), query, 0);
}

struct UnkGroundMoverShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBox3 vf_0x28(const void* data);
    u8 field_0x8[1];
};
struct UnkGroundMover {
    u8 pad_0x0[0x158];
    UnkGroundMoverShape* shape;
};
static inline UnkGroundMover* GetMover(UnkFlagged* flagged) {
    void** vtable = *reinterpret_cast<void***>(flagged);
    return reinterpret_cast<UnkGroundMover* (*)(UnkFlagged*)>(vtable[0x2a8 / 8])(flagged);
}

struct UnkGroundEntity {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, 3x4 row-major: the position is the last column
    u8 pad_0x68[0x1f8 - 0x68];
    UnkFlagged* movement;  // 0x1f8
    u8 pad_0x200[0x228 - 0x200];
    UnkModelUpdater_l171a08* field_0x228;
    u8 pad_0x230[0x378 - 0x230];
    u32 collision_mask;  // 0x378
};

// Lifts a ground point by the height the entity stands at, when something gives one.
static inline void LiftToStandingHeight(UnkGroundEntity* self, CVector3D* p) {
    if (self->movement) {
        if (fn_7100976588(self->movement)) {
            p->y = fn_7100977bec(self->movement) + p->y;
            return;
        }
        if (UnkGroundMover* mover = GetMover(self->movement)) {
            UnkBox3 bounds = mover->shape->vf_0x28(mover->shape->field_0x8);
            const f32 height = -bounds.min.y;
            p->y = height + p->y;
            return;
        }
    }
    if (self->field_0x228)
        p->y = self->field_0x228->height + p->y;
}

UnkGroundPoint fn_7100d7b540(UnkGroundEntity* self, const UnkGroundPoint* pos) {
    UnkGroundPoint result =
        pos ? *pos : UnkGroundPoint(self->transform[3], self->transform[7], self->transform[11]);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkSegmentShape shape;
    {
        CVector2D start;
        fn_710007b430(&start, &result);
        UnkGroundPoint below(result.x, result.y - 2000.0f, result.z);
        CVector2D end;
        fn_710007b430(&end, &below);
        UnkSegment2D seg(start, end);
        fn_7100d693ac(&shape, &seg);
    }
    {
        UnkHitObject_7101a20fa8 query(result);
        if (QueryTree(tree, self->collision_mask, &shape, Identity(), &query)) {
            result.x = query.hit.point.x;
            result.y = query.hit.point.y;
            result.z = query.hit.point.z;
            LiftToStandingHeight(self, &result);
        }
    }
    fn_7100d69400(&shape);
    return result;
}
