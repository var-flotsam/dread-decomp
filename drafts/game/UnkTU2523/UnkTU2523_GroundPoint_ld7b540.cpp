// Unit 2523 (CEntity's unit): the point on the ground below an entity (or below a given point), found by
// casting a segment 2000 units down and lifted by the entity's standing height. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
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

// A collision shape (0xc0 bytes) built from a segment and destroyed by fn_7100d69400.
struct UnkSegmentShape {
    u8 data[0xc0];
};

struct UnkHitObject_ld5b268 : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_ld5b268 {
    UnkHitObject_ld5b268* ptr;

    UnkHitRef_ld5b268() : ptr(nullptr) {}
    ~UnkHitRef_ld5b268() {
        if (UnkHitObject_ld5b268* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_ld5b268& operator=(const UnkHitRef_ld5b268& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_ld5b268 {
    f32 x, y, z;

    UnkHitVec_ld5b268(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ld5b268& operator=(const UnkHitVec_ld5b268& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): two references, an id, three vectors and flags.
struct UnkHit_ld5b268 {
    UnkHitRef_ld5b268 object;
    UnkHitRef_ld5b268 field_0x8;
    s32 id;
    UnkHitVec_ld5b268 point;
    UnkHitVec_ld5b268 field_0x20;
    UnkHitVec_ld5b268 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_ld5b268()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_ld5b268) == 0x48, "UnkHit_ld5b268 layout");

// The query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_ld5b268 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_ld5b268(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_ld5b268() { vtable = g_unk_7101a20ed8 + 2; }
};


static inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

struct UnkMtx44;
struct UnkShape;

struct UnkGroundBounds {
    CVector3D min;
    CVector3D max;
};
struct UnkGroundMoverShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkGroundBounds vf_0x28(const void* data);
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

// The entity's +0x228: a height at +0x60.
struct UnkGroundHeight {
    u8 pad_0x0[0x60];
    f32 field_0x60;
};

struct UnkGroundEntity {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, 3x4 row-major: the position is the last column
    u8 pad_0x68[0x1f8 - 0x68];
    UnkFlagged* movement;  // 0x1f8
    u8 pad_0x200[0x228 - 0x200];
    UnkGroundHeight* field_0x228;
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
            UnkGroundBounds bounds = mover->shape->vf_0x28(mover->shape->field_0x8);
            p->y = p->y - bounds.min.y;
            return;
        }
    }
    if (self->field_0x228)
        p->y = self->field_0x228->field_0x60 + p->y;
}

UnkGroundPoint fn_7100d7b540(UnkGroundEntity* self, const UnkGroundPoint* pos) {
    UnkGroundPoint result =
        pos ? *pos : UnkGroundPoint(self->transform[3], self->transform[7], self->transform[11]);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkSegmentShape shape;
    {
        CVector2D start;
        fn_710007b430(&start, &result);
        CVector3D below = {result.x, result.y + -2000.0f, result.z};
        CVector2D end;
        fn_710007b430(&end, &below);
        UnkSegment2D seg(start, end);
        fn_7100d693ac(&shape, &seg);
    }
    {
        UnkSegmentQuery_ld5b268 query(result);
        base::math::Matrix44 identity;
        SetIdentity(&identity);
        if (QueryCollisionTreeForTransformedShapeOverlaps(
                tree, self->collision_mask, reinterpret_cast<UnkShape*>(&shape),
                reinterpret_cast<const UnkMtx44*>(&identity), &query, 0)) {
            result.x = query.hit.point.x;
            result.y = query.hit.point.y;
            result.z = query.hit.point.z;
            LiftToStandingHeight(self, &result);
        }
    }
    fn_7100d69400(&shape);
    return result;
}
