// CMorphBallMovement's unit: takes a new hit. While the velocity is not zero, the shape is tested along it
// against the hit object's and a hit within 30 units replaces the new one; then writes the position one radius
// off the hit and keeps a copy of the current hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2509.h"
#include "game/UnkShape.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a5b258[];

// A vector copied component by component.
struct UnkHitVec_l94c51c {
    f32 x, y, z;

    UnkHitVec_l94c51c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l94c51c(const UnkHitVec_l94c51c& o) : x(o.x), y(o.y), z(o.z) {}
    UnkHitVec_l94c51c& operator=(const UnkHitVec_l94c51c& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// The shape test's hit, without the objects.
struct UnkShapeQuery_l94c51c {
    void** vtable;
    s32 id;
    UnkHitVec_l94c51c point;
    UnkHitVec_l94c51c field_0x18;
    UnkHitVec_l94c51c normal;
    u32 field_0x30;
    u32 flags;
    bool field_0x38;

    UnkShapeQuery_l94c51c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x18(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x30(0),
          flags(0) {
        vtable = g_unk_7101a5b258 + 2;
        field_0x38 = false;
    }
};

// A counted reference to the weak handle of the object hit.
struct UnkHitObject_l94c51c {
    WeakHandle* ptr = nullptr;

    UnkHitObject_l94c51c() = default;
    explicit UnkHitObject_l94c51c(WeakHandle* handle) { AssignRef(&ptr, handle); }
    ~UnkHitObject_l94c51c() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkCollisionHit_l94c51c {
    UnkHitObject_l94c51c object;
    UnkRefPtr field_0x8;
    s32 id;
    UnkHitVec_l94c51c point;       // 0x14
    UnkHitVec_l94c51c field_0x20;  // 0x20
    UnkHitVec_l94c51c normal;      // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l94c51c(WeakHandle* handle, const UnkShapeQuery_l94c51c& query)
        : object(handle), id(query.id), point(query.point), field_0x20(query.field_0x18), normal(query.normal),
          field_0x38(query.field_0x30), flags(query.flags), field_0x40(0) {}
};

// A shape; type 2 has a radius.
struct UnkRoundShape_l94c51c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18();
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8
};

struct UnkBallCollider_l94c51c {
    u8 pad_0x0[0x158];
    UnkRoundShape_l94c51c* shape;  // 0x158
};

struct UnkMorphBall_l94c51c {
    void** vtable;
    u8 pad_0x8[0x128 - 0x8];
    UnkCollisionHit_l94c51c current;  // 0x128
    u8 pad_0x170[0x1d8 - 0x170];
    base::math::CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x2288 - 0x1e4];
    u32 state;  // 0x2288
    u8 pad_0x228c[0x24d0 - 0x228c];
    UnkCollisionHit_l94c51c saved;  // 0x24d0
    u8 pad_0x2518[0x2538 - 0x2518];
    bool landed;  // 0x2538

    UnkBallCollider_l94c51c* vf_0x2a8() {
        return reinterpret_cast<UnkBallCollider_l94c51c* (*)(UnkMorphBall_l94c51c*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x218(UnkCollisionHit_l94c51c* hit) {
        reinterpret_cast<void (*)(UnkMorphBall_l94c51c*, UnkCollisionHit_l94c51c*)>(vtable[0x218 / 8])(this, hit);
    }
};
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, state) == 0x2288, "");
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, saved) == 0x24d0, "");
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, landed) == 0x2538, "");

struct UnkProbeSelf_l9488d8;
struct UnkProbePos_l9488d8;
struct UnkContactMovement_l947f64;
struct UnkContactHit_l947f64;
void fn_7100948718(UnkProbeSelf_l9488d8* self, UnkProbePos_l9488d8* pos);
void fn_7100947f64(UnkContactMovement_l947f64* self, UnkContactHit_l947f64* hit);

static inline UnkWeakTarget* Target(const UnkCollisionHit_l94c51c* hit) {
    WeakHandle* handle = hit->object.ptr;
    return handle ? handle->target : nullptr;
}

static inline bool IsNear(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a - eps <= b && a + eps >= b;
}

inline bool SameStep_l94c51c(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline UnkShape* ShapeOf(const UnkShape* collider) {
    return reinterpret_cast<UnkShape*>(collider->field_0x158);
}

// The handle block of a hit object, as the collision code sees it.
struct UnkColliderHandle_l94c51c {
    void** vtable;
    s32 ref_count;
    UnkShape* collider;  // 0x10
};

// The collider that `hit` refers to, or null.
static inline UnkShape* ColliderOf(const UnkCollisionHit_l94c51c* hit) {
    UnkColliderHandle_l94c51c* handle = reinterpret_cast<UnkColliderHandle_l94c51c*>(hit->object.ptr);
    return handle ? handle->collider : nullptr;
}

// The transform of `collider`, whose shape goes to `shape`.
inline base::math::Matrix44 TakeShape(UnkShape* collider, UnkShape*& shape) {
    shape = ShapeOf(collider);
    return fn_7100d36a2c(collider);
}

// Tests `shape`, placed by `transform`, along `offset` against `other`, placed by `other_transform`.
inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, UnkShape* shape,
                                     base::math::Matrix44&& transform, UnkShape*& other,
                                     base::math::Matrix44&& other_transform, UnkVec2Result&& offset,
                                     UnkShapeQuery_l94c51c* query) {
    return fn_7100d541c0(tester, shape, &transform, other, &other_transform, &offset, query, false);
}

// The squared distance between two points.
inline f32 DistanceSq(const UnkHitVec_l94c51c& a, const UnkHitVec_l94c51c& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

inline UnkHitVec_l94c51c operator*(f32 s, const UnkHitVec_l94c51c& v) {
    return UnkHitVec_l94c51c(s * v.x, s * v.y, s * v.z);
}
inline UnkHitVec_l94c51c operator-(const UnkHitVec_l94c51c& a, const UnkHitVec_l94c51c& b) {
    return UnkHitVec_l94c51c(a.x - b.x, a.y - b.y, a.z - b.z);
}

// The point one radius off `point`, against `into`.
inline void SetPosition(base::math::Vector3* position, const UnkHitVec_l94c51c& point,
                        const UnkHitVec_l94c51c& into, f32 radius) {
    UnkHitVec_l94c51c centre = point - radius * into;
    position->x = centre.x;
    position->y = centre.y;
    position->z = centre.z;
}

static inline void CopyHit(UnkCollisionHit_l94c51c* dst, const UnkCollisionHit_l94c51c* src) {
    reinterpret_cast<UnkAssignedSlot&>(dst->object) = reinterpret_cast<const UnkAssignedSlot&>(src->object);
    reinterpret_cast<UnkAssignedSlot&>(dst->field_0x8) = reinterpret_cast<const UnkAssignedSlot&>(src->field_0x8);
    dst->id = src->id;
    dst->point = src->point;
    dst->field_0x20 = src->field_0x20;
    dst->normal = src->normal;
    dst->field_0x38 = src->field_0x38;
    dst->flags = src->flags;
    dst->field_0x40 = src->field_0x40;
}

struct UnkMorphBall_l94c19c;
struct UnkCollisionHit_l94c19c;
void fn_710094c51c(UnkMorphBall_l94c19c* ball, UnkCollisionHit_l94c19c* new_hit, base::math::Vector3* position) {
    UnkMorphBall_l94c51c* self = reinterpret_cast<UnkMorphBall_l94c51c*>(ball);
    UnkCollisionHit_l94c51c* hit = reinterpret_cast<UnkCollisionHit_l94c51c*>(new_hit);
    u32 state = self->landed ? 2 : 1;
    if (self->state != state)
        fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(self), state, 0, 1);

    UnkRoundShape_l94c51c* shape = self->vf_0x2a8()->shape;
    u32 type = shape->vf_0x18();
    if (!shape || type != 2)
        return;

    base::math::CVector2D step;
    fn_710007b430(&step, &self->velocity);
    UnkShapeQuery_l94c51c query;
    UnkFlagged* flagged = reinterpret_cast<UnkFlagged*>(self);
    bool close = false;
    if (!SameStep_l94c51c(step, base::math::CVector2D{0.0f, 0.0f})) {
        UnkShape* other;
        u32 result = TestShapes(Tester(), ShapeOf(fn_7100976588(flagged)), fn_7100d36a2c(fn_7100976588(flagged)), other,
                                 TakeShape(ColliderOf(hit), other), UnkVec2Result(step.x, step.y), &query)
                         .bits;
        close = (result & 1) && DistanceSq(hit->point, query.point) < 900.0f;
    }
    // Within 30 units of the hit's own point.
    if (close) {
        SetPosition(position, query.point, query.field_0x18, shape->radius);

        UnkWeakTarget* target = Target(hit);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        UnkCollisionHit_l94c51c found(handle, query);
        self->vf_0x218(&found);
    } else {
        SetPosition(position, hit->point, hit->field_0x20, shape->radius);
        self->vf_0x218(hit);
    }

    fn_7100948718(reinterpret_cast<UnkProbeSelf_l9488d8*>(self), reinterpret_cast<UnkProbePos_l9488d8*>(position));
    if (Target(&self->current)) {
        fn_7100947f64(reinterpret_cast<UnkContactMovement_l947f64*>(self),
                      reinterpret_cast<UnkContactHit_l947f64*>(&self->current));
        CopyHit(&self->saved, &self->current);
    }
}
