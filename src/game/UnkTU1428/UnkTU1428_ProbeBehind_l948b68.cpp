// Unit 1428 (CMorphBallMovement's neighbourhood): queries the collision tree with the owner's shape, shrunk to
// 97% for the query, placed one radius back from the start of a ray, and returns the closest hit.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::RefCounted;
using base::math::CVector3D;

static inline CVector3D operator*(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l948b68 {
    RefCounted* ptr;

    UnkHitRef_l948b68() : ptr(nullptr) {}
    UnkHitRef_l948b68(const UnkHitRef_l948b68& other) : ptr(nullptr) {
        RefCounted* p = other.ptr;
        if (p) {
            ++p->ref_count;
            ptr = p;
        }
    }
    ~UnkHitRef_l948b68() {
        if (RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A vector copied component by component.
struct UnkHitVec_l948b68 {
    f32 x, y, z;

    UnkHitVec_l948b68(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l948b68(const UnkHitVec_l948b68& o) : x(o.x), y(o.y), z(o.z) {}
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and
// flags.
struct UnkHit_l948b68 {
    UnkHitRef_l948b68 object;
    UnkHitRef_l948b68 field_0x8;
    s32 id;
    UnkHitVec_l948b68 point;
    UnkHitVec_l948b68 field_0x20;
    UnkHitVec_l948b68 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l948b68()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l948b68(const UnkHit_l948b68& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), field_0x38(o.field_0x38), flags(o.flags), field_0x40(o.field_0x40) {}
};
static_assert(sizeof(UnkHit_l948b68) == 0x48, "layout");

// The query's callback object: the closest hit so far and the origin it is measured from. The vtables
// (reached through the GOT) are the callback's and its base's.
struct UnkShapeQuery_l948b68 {
    void** vtable;
    UnkHit_l948b68 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkShapeQuery_l948b68(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkShapeQuery_l948b68() { vtable = g_unk_7101a20ed8 + 2; }
};

// The shape queried: slot 0x10 deletes it, 0x18 gives its kind, 0x30 scales it and 0x40 gives a copy of a
// kind-2 one's shape. A kind-2 one has its radius at 0xa8.
struct UnkBallShape_l948b68 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    f32 radius;  // 0xa8

    void Delete() { reinterpret_cast<void (*)(UnkBallShape_l948b68*)>(vtable[0x10 / 8])(this); }
    s32 Kind() { return reinterpret_cast<s32 (*)(UnkBallShape_l948b68*)>(vtable[0x18 / 8])(this); }
    void Scale(f32 factor) {
        reinterpret_cast<void (*)(UnkBallShape_l948b68*, f32)>(vtable[0x30 / 8])(this, factor);
    }
    UnkBallShape_l948b68* Clone() {
        return reinterpret_cast<UnkBallShape_l948b68* (*)(UnkBallShape_l948b68*)>(vtable[0x40 / 8])(this);
    }
};

struct UnkBallBody_l948b68 {
    u8 pad_0x0[0x158];
    UnkBallShape_l948b68* shape;  // 0x158
};

struct UnkBallActor_l948b68 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38

    CVector3D GetPosition() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }
};

struct UnkBallLink_l948b68 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkBallSelf_l948b68 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallActor_l948b68* actor;  // 0x30
    u8 pad_0x38[0x178 - 0x38];
    UnkBallLink_l948b68* field_0x178;
    u8 pad_0x180[0x18c - 0x180];
    CVector3D center;  // 0x18c
    u8 pad_0x198[0x3c8 - 0x198];
    u32 collision_mask;  // 0x3c8

    UnkBallBody_l948b68* Body() {
        return reinterpret_cast<UnkBallBody_l948b68* (*)(UnkBallSelf_l948b68*)>(vtable[0x2a8 / 8])(this);
    }
    CVector3D GetCenter() const {
        return field_0x178 && field_0x178->field_0x10 ? center : actor->GetPosition();
    }
};
static_assert(__builtin_offsetof(UnkBallSelf_l948b68, collision_mask) == 0x3c8, "layout");

// The ray probed: its start and its direction.
struct UnkBallRay_l948b68 {
    u8 pad_0x0[0x14];
    CVector3D start;  // 0x14
    CVector3D dir;    // 0x20
};

UnkHit_l948b68 fn_7100948b68(UnkBallSelf_l948b68* self, const UnkBallRay_l948b68& ray) {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkBallShape_l948b68* body = self->Body()->shape;
    UnkBallShape_l948b68* ball = body->Kind() == 2 ? body : nullptr;
    UnkBallShape_l948b68* shape = ball->Clone();
    shape->Scale(0.97f);
    base::math::Matrix44 xf;
    base::math::CopyMatrix(&xf, fn_710002614c(&self->actor->transform));
    const CVector3D pos = ray.start - ball->radius * ray.dir;
    xf.m[3] = pos.x;
    xf.m[7] = pos.y;
    xf.m[11] = pos.z;
    UnkShapeQuery_l948b68 query(self->GetCenter());
    QueryCollisionTreeForTransformedShapeOverlaps(tree, self->collision_mask, reinterpret_cast<UnkShape*>(shape),
                                                  reinterpret_cast<const UnkMtx44*>(&xf), &query, 0);
    shape->Delete();
    return query.hit;
}
