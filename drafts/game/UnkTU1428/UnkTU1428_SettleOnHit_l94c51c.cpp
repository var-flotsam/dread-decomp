// CMorphBallMovement's unit: settles the morph ball on a hit. While it moves, its shape is tested against
// the hit object's and a close contact replaces the hit; the ball is placed one radius off and the floor
// hit is kept. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a5b258[];

struct UnkHitVec_l94c51c {
    f32 x, y, z;
    UnkHitVec_l94c51c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l94c51c {
    UnkRefPtr object;
    UnkRefPtr field_0x8;
    s32 id;
    UnkHitVec_l94c51c point;       // 0x14
    UnkHitVec_l94c51c field_0x20;  // 0x20
    UnkHitVec_l94c51c normal;      // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l94c51c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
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

// The ball's own shape.
struct UnkBallShape_l94c51c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8
};

struct UnkBallBody_l94c51c {
    u8 pad_0x0[0x158];
    UnkBallShape_l94c51c* shape;  // 0x158
};

// A collider as the shape test sees it.
struct UnkCollider_l94c51c {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkMorphBall_l94c51c {
    void** vtable;
    u8 pad_0x8[0x128 - 0x8];
    UnkCollisionHit_l94c51c floor;  // 0x128
    u8 pad_0x170[0x1d8 - 0x170];
    base::math::CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x2288 - 0x1e4];
    u32 state;  // 0x2288
    u8 pad_0x228c[0x24d0 - 0x228c];
    UnkCollisionHit_l94c51c last_floor;  // 0x24d0
    u8 pad_0x2518[0x2538 - 0x2518];
    bool landed;  // 0x2538

    UnkBallBody_l94c51c* GetBody() {
        return reinterpret_cast<UnkBallBody_l94c51c* (*)(UnkMorphBall_l94c51c*)>(vtable[0x2a8 / 8])(this);
    }
    void SetHit(UnkCollisionHit_l94c51c* hit) {
        reinterpret_cast<void (*)(UnkMorphBall_l94c51c*, UnkCollisionHit_l94c51c*)>(vtable[0x218 / 8])(this, hit);
    }
};
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, state) == 0x2288, "");
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, last_floor) == 0x24d0, "");
static_assert(__builtin_offsetof(UnkMorphBall_l94c51c, landed) == 0x2538, "");

void fn_7100948718(UnkMorphBall_l94c51c* self, base::math::Vector3* position);
void fn_7100947f64(UnkMorphBall_l94c51c* self, UnkCollisionHit_l94c51c* floor);

static inline UnkWeakTarget* Target(const UnkCollisionHit_l94c51c* hit) {
    WeakHandle* handle = static_cast<WeakHandle*>(hit->object.ptr);
    return handle ? handle->target : nullptr;
}

static inline bool NotNearZero(f32 v) {
    return !(v + 0.001f >= 0.0f) || v - 0.001f > 0.0f;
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

static inline UnkShape* ShapeOf(const void* collider) {
    return static_cast<const UnkCollider_l94c51c*>(collider)->shape;
}

static inline UnkShape* AsCollider(UnkWeakTarget* target) {
    return reinterpret_cast<UnkShape*>(target);
}

// The address of a value that lives to the end of the calling expression.
template <class T>
static inline void* TempPtr(const T& value) {
    return const_cast<T*>(&value);
}

static inline bool IsHit(const UnkColliderResult& result) {
    return result.bits & 1;
}

// Whether two points are within 30 units of each other.
static inline bool IsClose(const UnkHitVec_l94c51c& a, const UnkHitVec_l94c51c& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz < 900.0f;
}

static inline void CopyHit(UnkCollisionHit_l94c51c* dst, const UnkCollisionHit_l94c51c* src) {
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(&dst->object),
                  reinterpret_cast<const UnkAssignedSlot*>(&src->object));
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(&dst->field_0x8),
                  reinterpret_cast<const UnkAssignedSlot*>(&src->field_0x8));
    dst->id = src->id;
    dst->point = src->point;
    dst->field_0x20 = src->field_0x20;
    dst->normal = src->normal;
    dst->field_0x38 = src->field_0x38;
    dst->flags = src->flags;
    dst->field_0x40 = src->field_0x40;
}

void fn_710094c51c(UnkMorphBall_l94c51c* self, UnkCollisionHit_l94c51c* hit, base::math::Vector3* position) {
    u32 state = self->landed ? 2 : 1;
    if (self->state != state)
        fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), state, 0, 1);

    UnkBallShape_l94c51c* shape = self->GetBody()->shape;
    u32 type = shape->GetType();
    if (!shape || type != 2)
        return;

    base::math::CVector2D step;
    fn_710007b430(&step, &self->velocity);
    UnkShapeQuery_l94c51c query;
    UnkFlagged* flagged = reinterpret_cast<UnkFlagged*>(self);
    // While moving, the ball's shape is swept along `step` against the shape of what `hit` refers to.
    if ((NotNearZero(step.x) || NotNearZero(step.y)) &&
        IsHit(fn_7100d541c0(Tester(), ShapeOf(fn_7100976588(flagged)),
                            TempPtr(fn_7100d36a2c(fn_7100976588(flagged))), ShapeOf(Target(hit)),
                            TempPtr(fn_7100d36a2c(AsCollider(Target(hit)))),
                            TempPtr(base::math::CVector2D(step)), &query, false)) &&
        IsClose(hit->point, query.point)) {
        f32 radius = shape->radius;
        position->x = query.point.x - radius * query.field_0x18.x;
        position->y = query.point.y - radius * query.field_0x18.y;
        position->z = query.point.z - radius * query.field_0x18.z;

        UnkWeakTarget* target = Target(hit);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        UnkCollisionHit_l94c51c found;
        found.id = query.id;
        found.point = query.point;
        found.field_0x20 = query.field_0x18;
        found.normal = query.normal;
        found.field_0x38 = query.field_0x30;
        found.flags = query.flags;
        if (handle) {
            ++handle->ref_count;
            found.object.ptr = handle;
        }
        self->SetHit(&found);
    } else {
        f32 radius = shape->radius;
        position->x = hit->point.x - radius * hit->field_0x20.x;
        position->y = hit->point.y - radius * hit->field_0x20.y;
        position->z = hit->point.z - radius * hit->field_0x20.z;
        self->SetHit(hit);
    }

    fn_7100948718(self, position);
    if (Target(&self->floor)) {
        fn_7100947f64(self, &self->floor);
        CopyHit(&self->last_floor, &self->floor);
    }
}
