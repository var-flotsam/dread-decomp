// CShakernautAIComponent's unit: aims from a position towards a target and sweeps a shape from behind the
// aimed pose to the target; the way is clear unless something other than the owner is in it.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAimMatrix {
    f32 m[16];

    UnkAimMatrix& operator=(const UnkAimMatrix& other) {
        for (s32 i = 0; i < 16; i++)
            m[i] = other.m[i];
        return *this;
    }
};

void fn_71006afc28(void* self, const UnkAimMatrix* frame, const CVector3D* targetPos, f32* outAngle,
                   UnkAimMatrix* outMatrix, bool* inRange);

__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_710164a698;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_710164a6a4;

struct UnkShakernaut_l6af8ec {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

// The component a hit belongs to; +0x30 is the actor that owns it.
struct UnkPlasmaHitComponent_l6b5c00 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
};

struct UnkPlasmaHitEntity_l6b5c00 {
    u8 pad_0x0[0x10];
    UnkPlasmaHitComponent_l6b5c00* component;  // 0x10
};

struct UnkPlasmaHitObject_l6b5c00 : base::RefCounted {
    UnkPlasmaHitEntity_l6b5c00* entity;  // 0x10
};

// A counted reference, released when the count drops to zero.
template <class T>
struct UnkPlasmaRef_l6b5c00 {
    T* ptr;

    UnkPlasmaRef_l6b5c00() : ptr(nullptr) {}
    ~UnkPlasmaRef_l6b5c00() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkPlasmaVec_l6b5c00 {
    f32 x, y, z;
    UnkPlasmaVec_l6b5c00() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkPlasmaHit_l6b5c00 {
    UnkPlasmaRef_l6b5c00<UnkPlasmaHitObject_l6b5c00> object;
    UnkPlasmaRef_l6b5c00<base::RefCounted> field_0x8;
    s32 id;
    UnkPlasmaVec_l6b5c00 point;
    UnkPlasmaVec_l6b5c00 field_0x20;
    UnkPlasmaVec_l6b5c00 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkPlasmaHit_l6b5c00() : id(-1), fraction(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkPlasmaHit_l6b5c00) == 0x48, "UnkPlasmaHit_l6b5c00 layout");

struct UnkPlasmaQuery_l6b5c00 {
    void** vtable;
    UnkPlasmaHit_l6b5c00 hit;
    bool field_0x50;

    UnkPlasmaQuery_l6b5c00() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkPlasmaQuery_l6b5c00() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkPlasmaCollider_l6b5c00 {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

// The actor that owns what was hit, if it was a collision component.
inline UnkActor* HitActor_l6af8ec(const UnkPlasmaHit_l6b5c00& hit) {
    UnkPlasmaHitObject_l6b5c00* object = hit.object.ptr;
    if (object && object->entity) {
        UnkPlasmaHitComponent_l6b5c00* component = object->entity->component;
        if (component && fn_710009d50c(component->GetClass(), fn_710085fc44()))
            return component->actor;
    }
    return nullptr;
}

inline void SetIdentity_l6af8ec(UnkAimMatrix& matrix) {
    for (s32 i = 0; i < 16; i++)
        matrix.m[i] = 0.0f;
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
}

inline base::math::Vector3 Cross_l6af8ec(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Whether the sweep from behind the aimed pose to the target hits something that is not the owner, or no
// aim reaches it.
static bool IsBlocked_l6af8ec(UnkShakernaut_l6af8ec* self, UnkTree* tree, UnkActor* actor, const CVector3D* from,
                              const CVector3D* to, UnkShape* shape, bool* reachable) {
    base::math::Vector3 forward = to->x > from->x ? g_unk_710164a698 : g_unk_710164a6a4;
    base::math::Vector3 up(0.0f, 1.0f, 0.0f);
    base::math::Vector3 side = Cross_l6af8ec(up, forward);
    UnkAimMatrix frame;
    fn_71000769f0(reinterpret_cast<base::math::Matrix44*>(&frame), &side, &up, &forward, from);

    f32 angle;
    UnkAimMatrix pose;
    SetIdentity_l6af8ec(pose);
    fn_71006afc28(self, &frame, to, &angle, &pose, reachable);
    if (!*reachable)
        return true;

    CVector3D start = CVector3D{pose.m[3], pose.m[7], pose.m[11]} -
                      CVector3D{pose.m[0], pose.m[4], pose.m[8]} * 50.0f;
    CVector2D delta;
    {
        CVector3D offset = *to - start;
        fn_710007b430(&delta, &offset);
    }
    UnkAimMatrix xf;
    SetIdentity_l6af8ec(xf);
    xf.m[3] = start.x;
    xf.m[7] = start.y;
    xf.m[11] = start.z;

    u32 mask = static_cast<UnkPlasmaCollider_l6b5c00*>(self->actor->field_0x1f8)->mask;
    UnkPlasmaQuery_l6b5c00 query;
    bool blocked = false;
    if (SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                       reinterpret_cast<const Vec2*>(&delta), &query, false))
        blocked = HitActor_l6af8ec(query.hit) != actor;
    return blocked;
}

bool fn_71006af8ec(UnkShakernaut_l6af8ec* self, const CVector3D* from, const CVector3D* to, UnkShape* shape,
                   bool* reachable) {
    UnkActor* actor = fn_7100d7c990(self->actor);
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    if (tree && IsBlocked_l6af8ec(self, tree, actor, from, to, shape, reachable))
        return false;
    return true;
}
