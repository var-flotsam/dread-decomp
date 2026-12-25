// behaviortree::CInPathPatrolAction's unit: whether the owner stands in the patrol box round its target and
// faces the target. In mode 2 the box is first turned to the slope of the floor under the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::spatial::COBox2D;

// A reference to a counted object, released when the count drops to zero.
struct UnkPatrolHitRef_l38c4c8 {
    base::RefCounted* ptr;

    UnkPatrolHitRef_l38c4c8() : ptr(nullptr) {}
    ~UnkPatrolHitRef_l38c4c8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkPatrolHitVec_l38c4c8 {
    f32 x, y, z;

    UnkPatrolHitVec_l38c4c8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkPatrolHit_l38c4c8 {
    UnkPatrolHitRef_l38c4c8 object;
    UnkPatrolHitRef_l38c4c8 field_0x8;
    s32 id;
    UnkPatrolHitVec_l38c4c8 point;
    UnkPatrolHitVec_l38c4c8 field_0x20;
    UnkPatrolHitVec_l38c4c8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkPatrolHit_l38c4c8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkPatrolHit_l38c4c8) == 0x48, "UnkPatrolHit_l38c4c8 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkPatrolSegmentQuery_l38c4c8 {
    void** vtable;
    UnkPatrolHit_l38c4c8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkPatrolSegmentQuery_l38c4c8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkPatrolSegmentQuery_l38c4c8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkPatrolSegment_l38c4c8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkPatrolSegment_l38c4c8(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A point projected onto the plane.
struct UnkPatrolPoint2D_l38c4c8 : CVector2D {
    explicit UnkPatrolPoint2D_l38c4c8(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The shape that was hit: vf_0x18 gives its kind; kind 0x10 holds polygons at +0xa8.
struct UnkPatrolShape_l38c4c8 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[0x10];  // 0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkPatrolShape_l38c4c8*)>(vtable[0x18 / 8])(this); }
};

struct UnkPatrolEntity_l38c4c8 {
    u8 pad_0x0[0x158];
    UnkPatrolShape_l38c4c8* shape;
};

struct UnkPatrolCollider_l38c4c8 : base::RefCounted {
    u8 pad_0x10_[0x10 - sizeof(base::RefCounted)];
    UnkPatrolEntity_l38c4c8* entity;  // 0x10
};

struct UnkRotatedShape_a48fe0;
struct UnkRotatedShapeDesc_a48fe0;

// The box as a shape that points are tested against.
struct UnkPatrolBoxShape_l38c4c8 {
    u8 data[0xd8];

    explicit UnkPatrolBoxShape_l38c4c8(const COBox2D& box) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this),
                      reinterpret_cast<const UnkRotatedShapeDesc_a48fe0*>(&box));
    }
    ~UnkPatrolBoxShape_l38c4c8() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
    bool Contains(const CVector2D* point) asm("fn_7100d6884c");
};

// The owner's facing source at +0x218: vtable slot 0x370 gives its facing direction.
struct UnkPatrolFacing_l38c4c8 {
    void** vtable;

    Vector3 Direction() {
        return reinterpret_cast<Vector3 (*)(UnkPatrolFacing_l38c4c8*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkPatrolSettings_l38c4c8 {
    u8 pad_0x0[0xec];
    s32 mode;  // 0xec
};

struct UnkPatrolAI_l38c4c8 {
    u8 pad_0x0[0x1610];
    UnkPatrolSettings_l38c4c8* settings;  // 0x1610
};

struct UnkInPathPatrolAction_l38c4c8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38c4c8* ai;  // 0x30
    u8 pad_0x38[0x94];
    f32 half_width;  // 0xcc
};

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline Vector3 Translation(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline f32 AngleBetween(const CVector3D& a, const CVector3D& b) {
    f32 cosine = Dot(a, b) / (Length(a) * Length(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.14159265f;
    return acosf(cosine);
}

// The shape that was hit when it is of `kind`, otherwise null.
static inline UnkPatrolShape_l38c4c8* ShapeOfKind(const UnkPatrolHit_l38c4c8& hit, s32 kind) {
    UnkPatrolShape_l38c4c8* shape = static_cast<UnkPatrolCollider_l38c4c8*>(hit.object.ptr)->entity->shape;
    return shape->Kind() == kind ? shape : nullptr;
}

bool fn_710038c4c8(UnkInPathPatrolAction_l38c4c8* self) {
    if (self->owner && self->owner->field_0x220 &&
        fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), fn_7100d2b3a8()))
        return false;

    UnkPatrolPoint2D_l38c4c8 target2D(Position(fn_7100d7c990(self->owner)));
    f32 height = self->half_width;
    f32 width = height + height;

    COBox2D box;
    {
        UnkPatrolPoint2D_l38c4c8 center(Position(fn_7100d7c990(self->owner)));
        box.center.x = center.x;
        box.center.y = center.y;
        box.axis_x = {1.0f, 0.0f};
        box.axis_y = {-0.0f, 1.0f};
        box.size = {width, height};
        box.offset = 0.0f;
        box.angle = 0.0f;
    }
    if (self->ai->settings->mode == 2) {
        // Turn the box to the slope of the polygon edge under the owner, if there is one.
        CVector2D from = {self->owner->field_0x44, self->owner->field_0x54};
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        CVector2D up = {m.m[1], m.m[5]};
        UnkPatrolSegment_l38c4c8 segment(from, from - up * (self->owner->field_0x37c + 50.0f));
        UnkPatrolSegmentQuery_l38c4c8 query(Position(self->owner));
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            if (UnkPatrolShape_l38c4c8* shape = ShapeOfKind(query.hit, 0x10)) {
                UnkSegment2D edge =
                    fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(shape->polygons), query.hit.id);
                UnkVec2Result normal = fn_7100125e78(&edge);
                f32 slope = AngleBetween(CVector3D{normal.x, normal.y, 0.0f}, CVector3D{0.0f, 1.0f, 0.0f});
                SetOBox2DAngleAndRebuildAxes(&box, slope + box.angle);
            }
        }
    }

    UnkPatrolBoxShape_l38c4c8 area(box);
    bool inside;
    {
        UnkPatrolPoint2D_l38c4c8 position(Position(self->owner));
        inside = area.Contains(&position);
    }
    const UnkActor* target = fn_7100d7c990(self->owner);
    UnkPatrolFacing_l38c4c8* facing = static_cast<UnkPatrolFacing_l38c4c8*>(self->owner->field_0x218);
    Vector3 toTarget = Translation(target) - Translation(self->owner);
    Vector3 direction = Normalized(toTarget);
    bool facesTarget = !(Dot(direction, facing->Direction()) < 0.001f);
    return inside && facesTarget;
}
