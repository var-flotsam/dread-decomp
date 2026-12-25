// CChozoRobotSoldierCannonShotAttack's unit: picks the shot's aim point, builds the cannon's frame facing
// it, sweeps a shape from behind the muzzle to the point and accepts the point when nothing but the
// owner's target is in the way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

// The component a hit belongs to; +0x30 is the actor that owns it.
struct UnkCannonHitComponent_l464be8 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
};

struct UnkCannonHitEntity_l464be8 {
    u8 pad_0x0[0x10];
    UnkCannonHitComponent_l464be8* component;  // 0x10
};

struct UnkCannonHitObject_l464be8 : base::RefCounted {
    UnkCannonHitEntity_l464be8* entity;  // 0x10
};

// A counted reference, released when the count drops to zero.
template <class T>
struct UnkCannonRef_l464be8 {
    T* ptr;

    UnkCannonRef_l464be8() : ptr(nullptr) {}
    ~UnkCannonRef_l464be8() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCannonVec_l464be8 {
    f32 x, y, z;
    UnkCannonVec_l464be8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCannonHit_l464be8 {
    UnkCannonRef_l464be8<UnkCannonHitObject_l464be8> object;
    UnkCannonRef_l464be8<base::RefCounted> field_0x8;
    s32 id;
    UnkCannonVec_l464be8 point;
    UnkCannonVec_l464be8 field_0x20;
    UnkCannonVec_l464be8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCannonHit_l464be8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCannonHit_l464be8) == 0x48, "UnkCannonHit_l464be8 layout");

// The hit query the sweep fills.
struct UnkCannonQuery_l464be8 {
    void** vtable;
    UnkCannonHit_l464be8 hit;
    bool field_0x50;

    UnkCannonQuery_l464be8() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkCannonQuery_l464be8() { vtable = g_unk_7101a20ed8 + 2; }
};

// A circle shape on the stack.
struct UnkCannonShape_l464be8 {
    u64 storage[0x16];

    UnkCannonShape_l464be8(const void* source, f32 size) {
        fn_7100d6169c(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), source, size);
    }
    ~UnkCannonShape_l464be8() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

struct UnkSelf_710046514c;
struct UnkVec3_46514c;
bool fn_710046514c(UnkSelf_710046514c* self, UnkVec3_46514c* out);
void fn_7100466d54(void* self, const Matrix44* frame, const CVector3D* targetPos, f32* outAngle,
                   Matrix44* outMatrix, bool flag);

__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101649770;  // facing when the aim is ahead
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164977c;  // facing otherwise
__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649758[];       // the swept shape's source

struct UnkCannonOwnerData_l464be8 {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;  // 0x3cc
};

struct UnkCannonOwner_l464be8 {
    u8 pad_0x0[0x1f8];
    UnkCannonOwnerData_l464be8* data;  // 0x1f8
};

struct UnkCannonShotAttack_l464be8 {
    u8 pad_0x0[0x8];
    UnkCannonOwner_l464be8* owner;  // 0x8
};

static inline Matrix44 Identity_l464be8() {
    Matrix44 m;
    for (f32& v : m.m)
        v = 0.0f;
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

// The actor that owns the component hit, if the hit is a collision component.
inline UnkActor* HitActor_l464be8(const UnkCannonHit_l464be8& hit) {
    UnkCannonHitObject_l464be8* object = hit.object.ptr;
    if (object && object->entity) {
        UnkCannonHitComponent_l464be8* component = object->entity->component;
        if (component && fn_710009d50c(component->GetClass(), fn_710085fc44()))
            return component->actor;
    }
    return nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100464be8(UnkLineOfFire_l477e48* line, const base::math::Vector3* target, void* result, u32) {
    UnkCannonShotAttack_l464be8* self = reinterpret_cast<UnkCannonShotAttack_l464be8*>(line);
    CVector3D* out = static_cast<CVector3D*>(result);
    CVector3D aim;
    aim.x = 0.0f;
    aim.y = 0.0f;
    aim.z = 0.0f;
    if (!fn_710046514c(reinterpret_cast<UnkSelf_710046514c*>(self), reinterpret_cast<UnkVec3_46514c*>(&aim)))
        return false;
    UnkActor* actor = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    if (tree) {
        const CVector3D& facing = aim.x > target->x ? g_unk_7101649770 : g_unk_710164977c;
        CVector3D front;
        front.x = facing.x;
        front.y = facing.y;
        front.z = facing.z;
        CVector3D up;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        CVector3D side = {up.y * front.z - up.z * front.y, up.z * front.x - up.x * front.z,
                          up.x * front.y - up.y * front.x};
        Matrix44 frame;
        fn_71000769f0(&frame, &side, &up, &front, target);
        f32 angle;
        Matrix44 muzzle = Identity_l464be8();
        fn_7100466d54(self, &frame, &aim, &angle, &muzzle, false);

        UnkCannonShape_l464be8 shape(g_unk_7101649758, 20.0f);
        // 50 units behind the muzzle, along its x axis.
        CVector3D along = {muzzle.m[0], muzzle.m[4], muzzle.m[8]};
        CVector3D position = {muzzle.m[3], muzzle.m[7], muzzle.m[11]};
        CVector3D from = {position.x - along.x * 50.0f, position.y - along.y * 50.0f, position.z - along.z * 50.0f};
        CVector2D delta;
        {
            CVector3D move = aim - from;
            fn_710007b430(&delta, &move);
        }
        Matrix44 start = Identity_l464be8();
        start.m[3] = from.x;
        start.m[7] = from.y;
        start.m[11] = from.z;
        const u32 mask = self->owner->data->collision_mask;
        {
            UnkCannonQuery_l464be8 query;
            if (SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                               reinterpret_cast<const UnkMtx44*>(&start),
                                               reinterpret_cast<const Vec2*>(&delta), &query, false) &&
                HitActor_l464be8(query.hit) != actor)
                return false;
        }
    }
    if (out) {
        out->x = aim.x;
        out->y = aim.y;
        out->z = aim.z;
    }
    return true;
}
