// behaviortree::CChaseTargetAction's unit (471): while the owner's AI chases, casts a segment from the owner
// across to its target and keeps the first hit, unless it is a marked collision component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkChaseRef_l37b7b4 {
    base::RefCounted* ptr;

    UnkChaseRef_l37b7b4() : ptr(nullptr) {}
    UnkChaseRef_l37b7b4(const UnkChaseRef_l37b7b4& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkChaseRef_l37b7b4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkChaseRef_l37b7b4& operator=(const UnkChaseRef_l37b7b4& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Reset() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

struct UnkChaseVec_l37b7b4 {
    f32 x, y, z;

    UnkChaseVec_l37b7b4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkChaseVec_l37b7b4& operator=(const UnkChaseVec_l37b7b4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// What was hit: the object and a second reference; the first two members of a hit.
struct UnkChaseHandle_l37b7b4 {
    UnkChaseRef_l37b7b4 object;
    UnkChaseRef_l37b7b4 field_0x8;

    void Reset() {
        object.Reset();
        field_0x8.Reset();
    }
};

// A collision hit (0x48 bytes).
struct UnkChaseHit_l37b7b4 {
    UnkChaseRef_l37b7b4 object;
    UnkChaseRef_l37b7b4 field_0x8;
    s32 id;
    UnkChaseVec_l37b7b4 point;
    UnkChaseVec_l37b7b4 field_0x20;
    UnkChaseVec_l37b7b4 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkChaseHit_l37b7b4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkChaseHit_l37b7b4& operator=(const UnkChaseHit_l37b7b4& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkChaseHit_l37b7b4) == 0x48, "UnkChaseHit_l37b7b4 layout");

// The hit query the cast fills.
struct UnkChaseQuery_l37b7b4 {
    void** vtable;
    UnkChaseHit_l37b7b4 hit;
    bool field_0x50;

    UnkChaseQuery_l37b7b4() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkChaseQuery_l37b7b4() { vtable = g_unk_7101a20ed8 + 2; }
};

// A segment in the plane: its ends and the step from one to the other.
struct UnkChaseSegment_l37b7b4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkChaseSegment_l37b7b4(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

struct UnkChaseAI_l37b7b4 {
    void** vtable;
    f32 vf_0x698() { return reinterpret_cast<f32 (*)(UnkChaseAI_l37b7b4*)>(vtable[0x698 / 8])(this); }
};

struct UnkChaseMask_l37b7b4 {
    u8 pad_0x0[0x3cc];
    u32 mask;
};

struct UnkChaseColliderOwner_l37b7b4 {
    u8 pad_0x0[0x208];
    void* field_0x208;
};

struct UnkChaseCollider_l37b7b4 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkChaseColliderOwner_l37b7b4* owner;  // +0x30
};

struct UnkChaseHitTarget_l37b7b4 {
    u8 pad_0x0[0x10];
    UnkChaseCollider_l37b7b4* component;  // +0x10
};

struct UnkChaseHitObject_l37b7b4 : base::RefCounted {
    UnkChaseHitTarget_l37b7b4* target;  // +0x10
};

struct UnkChaseAction_l37b7b4 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // +0x18
};

// A zero whose constructor is not constexpr, so the static is guarded.
struct UnkChaseStaticZero_l37b7b4 {
    u32 value;
    UnkChaseStaticZero_l37b7b4() : value(0) {}
};

inline const UnkChaseStaticZero_l37b7b4& UnkChaseStaticZero_l37b7b4_Get() {
    static UnkChaseStaticZero_l37b7b4 s_value asm("g_unk_71726b5354");
    return s_value;
}

inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Whether the hit object is a collision component whose owner has +0x208 set: such hits are passed over.
inline bool IsPassedOver(const UnkChaseHandle_l37b7b4& handle) {
    UnkChaseHitObject_l37b7b4* object = static_cast<UnkChaseHitObject_l37b7b4*>(handle.object.ptr);
    if (!object || !object->target)
        return false;
    UnkChaseCollider_l37b7b4* component = object->target->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) || !component->owner)
        return false;
    return component->owner->field_0x208 != nullptr;
}

bool fn_710037b7b4(UnkChaseAction_l37b7b4* self, UnkChaseHit_l37b7b4* out) {
    reinterpret_cast<UnkChaseHandle_l37b7b4*>(out)->Reset();
    out->flags = UnkChaseStaticZero_l37b7b4_Get().value;

    if (!self->actor)
        return true;
    UnkChaseAI_l37b7b4* ai = static_cast<UnkChaseAI_l37b7b4*>(self->actor->field_0x240);
    if (!ai || !(ai->vf_0x698() > -0.001f))
        return true;

    UnkActor* target = fn_7100d7c990(self->actor);
    if (!target)
        return false;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    if (!tree)
        return false;
    UnkActor* actor = self->actor;
    UnkChaseMask_l37b7b4* flagged = static_cast<UnkChaseMask_l37b7b4*>(actor->field_0x218);
    if (!flagged)
        return false;

    const f32 dx = target->field_0x44 - actor->field_0x44;
    CVector2D from;
    {
        const base::math::Vector3 position = Position(actor);
        fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
    }
    UnkChaseQuery_l37b7b4 query;
    UnkChaseSegment_l37b7b4 segment(from, CVector2D{dx, 0.0f} + from);
    if (fn_7100d5c518(tree, flagged->mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        UnkChaseHandle_l37b7b4 handle = reinterpret_cast<const UnkChaseHandle_l37b7b4&>(query.hit);
        if (!IsPassedOver(handle))
            *out = query.hit;
    }
    return true;
}
