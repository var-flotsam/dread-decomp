// CGooplotJumpAttack's unit (848): whether the way from the owner to its target is clear. The owner's collider is
// swept towards the target (its position when it has one, else three of its colliders, by name), stopping a
// little short; the first sweep that meets nothing gives true. When all are blocked, `dir` gets back its x and y
// with z cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CGooplotJumpAttack.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e7008;  // the owner's collider name

// A collider as the sweep uses it: slot 0x70 gives its world transform, its shape is at +0x158.
struct UnkGooplotCollider_l59462c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Matrix44& vf_0x70();
    u8 pad_0x8[0x150];
    UnkShape* shape;  // 0x158
};

struct UnkGooplotLayers_l59462c {
    u8 pad_0x0[0x3c8];
    u32 mask;
};

struct UnkGooplotActor_l59462c {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x210 - 0x78];
    void* field_0x210;
    UnkGooplotLayers_l59462c* layers;  // 0x218
    u8 pad_0x220[0x2a0 - 0x220];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkGooplotActor_l59462c, collision) == 0x2a0, "UnkGooplotActor_l59462c layout");

struct UnkGooplotJumpAttack {
    u8 pad_0x0[0x8];
    UnkGooplotActor_l59462c* owner;
};

// The x and y of a 3D vector.
struct UnkFlat_l59462c : CVector2D {
    explicit UnkFlat_l59462c(const CVector3D& v) { fn_710007b430(this, &v); }
    UnkFlat_l59462c(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkFlat_l59462c operator*(f32 scale) const { return UnkFlat_l59462c(scale * x, scale * y); }
};

static inline UnkGooplotCollider_l59462c* FindCollider(UnkCollisionContainer* collision, const CStrId& name) {
    return reinterpret_cast<UnkGooplotCollider_l59462c*>(fn_71008640a4(collision, &name));
}

static inline UnkGooplotActor_l59462c* Target(UnkGooplotActor_l59462c* actor) {
    return reinterpret_cast<UnkGooplotActor_l59462c*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)));
}

static inline Vector3 Translation(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }
static inline void GetPosition(const UnkGooplotActor_l59462c* actor, Vector3* out) {
    *out = Translation(actor->transform);
}

// From `from` to the transform's position, and the same in the plane.
static inline CVector3D Offset(const Matrix44& to, const Vector3& from) {
    return CVector3D{to.m[3] - from.x, to.m[7] - from.y, to.m[11] - from.z};
}
static inline CVector3D FlatOffset(const Matrix44& to, const Vector3& from) {
    return CVector3D{to.m[3] - from.x, to.m[7] - from.y, 0.0f};
}

static inline f32 Length(const CVector3D& v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

static inline void Divide(CVector3D* v, f32 d) {
    v->x /= d;
    v->y /= d;
    v->z /= d;
}

static inline bool Sweep(UnkTree* tree, u32 mask, UnkShape* shape, const Matrix44& from, const CVector2D& delta) {
    return SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&from),
                                          reinterpret_cast<const Vec2*>(&delta), nullptr, false);
}

bool fn_710059462c(UnkGooplotJumpAttack* self, CVector3D* dir) {
    UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
    UnkTree* tree = world ? static_cast<UnkTree*>(world->field_0x820) : nullptr;

    UnkGooplotActor_l59462c* owner = self->owner;
    UnkCollisionContainer* own_collision = owner->collision;
    Vector3 from;
    GetPosition(owner, &from);
    UnkGooplotActor_l59462c* target = Target(owner);
    UnkCollisionContainer* collision = target->collision;

    CStrId leg_name("RightLeg004", true);
    CStrId chest_name("Chest001", true);
    UnkGooplotCollider_l59462c* own = FindCollider(own_collision, g_unk_71726e7008);
    UnkGooplotCollider_l59462c* chest = FindCollider(collision, chest_name);
    UnkGooplotCollider_l59462c* body = FindCollider(collision, GameManagerIdTable().field_0x1650);
    UnkGooplotCollider_l59462c* leg = FindCollider(collision, leg_name);
    u32 mask = self->owner->layers->mask;
    const f32 start_y = dir->y;
    const f32 start_x = dir->x;

    if (target->field_0x210) {
        *dir = Offset(target->transform, from);
        f32 distance = Length(*dir);
        dir->z = 0.0f;
        Divide(dir, distance);
        distance -= 16.0f;
        UnkShape* shape = own->shape;
        const Matrix44& xform = fn_710002614c(&self->owner->transform);
        if (!Sweep(tree, mask, shape, xform, UnkFlat_l59462c(*dir) * distance))
            return true;

        *dir = FlatOffset(target->transform, from);
        distance = Length(*dir);
        Divide(dir, distance);
        if (!Sweep(tree, mask, shape, xform, UnkFlat_l59462c(*dir) * distance))
            return true;
    } else {
        *dir = FlatOffset(body->vf_0x70(), from);
        f32 distance = Length(*dir);
        Divide(dir, distance);
        distance -= 16.0f;
        UnkShape* shape = own->shape;
        const Matrix44& xform = fn_710002614c(&self->owner->transform);
        if (!Sweep(tree, mask, shape, xform, UnkFlat_l59462c(*dir) * distance))
            return true;

        *dir = FlatOffset(chest->vf_0x70(), from);
        distance = Length(*dir) - 16.0f;
        Divide(dir, distance);
        if (!Sweep(tree, mask, shape, xform, UnkFlat_l59462c(*dir) * distance))
            return true;

        *dir = FlatOffset(leg->vf_0x70(), from);
        distance = Length(*dir);
        Divide(dir, distance);
        distance -= 25.0f;
        if (!Sweep(tree, mask, shape, xform, UnkFlat_l59462c(*dir) * distance))
            return true;
    }
    *dir = CVector3D{start_x, start_y, 0.0f};
    return false;
}
