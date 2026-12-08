// CPowerBombMovement unit (tools/tu_map.py, unit 1612): whether the point at `pos` plus `offset` (turned by
// the owner's angles) is blocked: true when nothing is hit there, or when the hit is a breakable tile group
// the movement accepts. Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBTObserverComponent;
UnkQueryObj* fn_7100ca7494(UnkBTObserverComponent* self, void* query);

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_laaf0b0 {
    base::RefCounted* ptr;

    UnkHitRef_laaf0b0() : ptr(nullptr) {}
    ~UnkHitRef_laaf0b0() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_laaf0b0 {
    f32 x, y, z;

    UnkHitVec_laaf0b0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_laaf0b0 {
    UnkHitRef_laaf0b0 object;
    UnkHitRef_laaf0b0 field_0x8;
    s32 id;
    UnkHitVec_laaf0b0 point;
    UnkHitVec_laaf0b0 field_0x20;
    UnkHitVec_laaf0b0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_laaf0b0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_laaf0b0) == 0x48, "UnkCollisionHit_laaf0b0 layout");

bool fn_7100d5b268(void* tree, u32 mask, const CVector3D* from, const base::math::Vector3* to, UnkCollisionHit_laaf0b0* hit,
                   bool a, bool b);

struct UnkHitEntity_laaf0b0 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkHitObject_laaf0b0 {
    u8 pad_0x0[0x10];
    UnkHitEntity_laaf0b0* entity;  // 0x10
};

struct UnkPowerBombOwner_laaf0b0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkPowerBombMovement_laaf0b0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPowerBombOwner_laaf0b0* owner;  // 0x30

    bool vf_0x300(u32 state) {
        return reinterpret_cast<bool (*)(UnkPowerBombMovement_laaf0b0*, u32)>(vtable[0x300 / 8])(this, state);
    }
};

bool fn_7100aaf0b0(UnkPowerBombMovement_laaf0b0* self, const CVector3D* pos, const base::math::Vector3* offset) {
    UnkPowerBombOwner_laaf0b0* owner = self->owner;
    if (!owner)
        return false;
    base::math::Vector3 turned = RotateVec3ByAngles(*offset, owner->xform.GetAngle());

    UnkGameManager* gm = g_unk_7101d47310;
    void* tree = gm->field_0x608 ? gm->field_0x608->field_0x820 : nullptr;
    if (!tree)
        return false;

    UnkCollisionHit_laaf0b0 hit;
    base::math::Vector3 at(pos->x + turned.x, pos->y + turned.y, pos->z + turned.z);
    if (!fn_7100d5b268(tree, 9, pos, &at, &hit, true, true) &&
        !fn_7100ca7494(reinterpret_cast<UnkBTObserverComponent*>(g_unk_7101d47310->field_0x1af8),
                       const_cast<CVector3D*>(pos)))
        return true;

    UnkHitObject_laaf0b0* object = reinterpret_cast<UnkHitObject_laaf0b0*>(hit.object.ptr);
    if (object && object->entity) {
        ReflectedObject* component = object->entity->component;
        if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_7100ca0484())) {
            at = base::math::Vector3(pos->x + turned.x, pos->y + turned.y, pos->z + turned.z);
            if (UnkQueryObj* tile = fn_7100ca2048(component, &at, 1)) {
                if (self->vf_0x300(fn_7100c9e960(tile)))
                    return true;
            }
        }
    }
    return false;
}
