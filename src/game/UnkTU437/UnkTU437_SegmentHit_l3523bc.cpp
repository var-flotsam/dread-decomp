// Unit 437: whether the segment between two points (projected onto the plane) reaches the object at
// **self: true when nothing is hit, or when the first hit is on a CCollisionComponent whose +0x30 is
// that object and its flags lack 0x1000; false for any other hit, or when there is no tracker.
// Built from the segment query of src/game/CCharacterMovement.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/UnkProjected2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAimFilterSelf_ovb0198u.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkSegmentHitQuery_ovb0198u.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHitComponent_ovb0198u : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* named;  // 0x30
};

struct UnkHitEntity_ovb0198u {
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
    virtual u32 GetFlags();  // 0x58
    u8 pad_0x8[0x8];
    UnkHitComponent_ovb0198u* component;  // 0x10
};

struct UnkHitObject_ovb0198u {
    u8 pad_0x0[0x10];
    UnkHitEntity_ovb0198u* entity;  // 0x10
};

// A point on the plane as a 3D point.
static inline CVector3D OnPlane_ovb0198u(const CVector2D& p) {
    return CVector3D{p.x, p.y, 0.0f};
}

bool fn_71003523bc(UnkAimFilterSelf_ovb0198u* self, const CVector3D* a, const CVector3D* b) {
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    if (!tree)
        return false;
    UnkSegmentHitQuery_ovb0198u query(OnPlane_ovb0198u(UnkProjected2D{*a}));
    UnkHitSegment2D segment(UnkProjected2D{*a}, UnkProjected2D{*b});
    if (!fn_7100d5c518(tree, 0x1089, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return true;
    UnkHitObject_ovb0198u* object = reinterpret_cast<UnkHitObject_ovb0198u*>(query.hit.object.ptr);
    if (!object)
        return false;
    UnkHitEntity_ovb0198u* entity = object->entity;
    if (!entity)
        return false;
    if (entity->GetFlags() & 0x1000)
        return false;
    UnkHitComponent_ovb0198u* component = entity->component;
    void* named = nullptr;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        named = component->named;
    return named == *self->target;
}
