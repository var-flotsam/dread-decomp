// CCharClassBaseTriggerComponent unit: rebuilds the trigger's collider and gives it a rotated shape
// placed at the actor's position plus an offset. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"
#include <math.h>

// The trigger's collider: created by the collision manager, then configured through its vtable.
struct UnkBaseTriggerCollider {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool on);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 value);
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78(const base::math::Matrix44& transform);
};

// An actor as seen here: its name and its transform.
struct UnkBaseTriggerActor {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
    base::math::Matrix44 transform;      // 0x38 (passed by address only)
};

// The trigger's logic-shape reference (+0x9d0): the property it is read from (+0x9d8), whether it
// is resolved (+0xa00: 1 to resolve, 2 resolved) and the weak handle it resolved to (+0xa08).
struct UnkBaseTriggerRef {
    void** vtable;
    u8 source[0x30 - 0x8];  // 0x9d8
    s32 state;              // 0xa00
    u8 pad_0xa04[4];
    base::CountedRef handle;  // 0xa08
};

struct UnkBaseTrigger {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBaseTriggerActor* owner;  // 0x30
    u8 pad_0x38[0x80 - 0x38];
    u32 field_0x80;
    u8 pad_0x84[4];
    UnkBaseTriggerCollider* collider;  // 0x88
    void* shape;                       // 0x90
    u8 pad_0x98[0x9d0 - 0x98];
    UnkBaseTriggerRef shape_ref;  // 0x9d0
};

struct UnkManager_7100863a8c;
struct UnkCollisionObject;
struct UnkStruct_71007e44b8;
struct UnkObj_71007e44b8;
struct UnkTriggerCollider_b0058;

// What the rotated shape is built from: its centre, its rotation, its two extents and its angle.
struct UnkRotatedShapeDesc_a48fe0 {
    base::math::CVector2D center;  // 0x0
    base::math::CVector2D axis_x;  // 0x8
    base::math::CVector2D axis_y;  // 0x10
    base::math::CVector2D size;    // 0x18
    f32 angle;                     // 0x20
    u32 field_0x24;                // 0x24
};

struct UnkRotatedShape_a48fe0;
void fn_7100d68324(UnkRotatedShape_a48fe0* self, const UnkRotatedShapeDesc_a48fe0* desc);

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// Has the manager create the collider for `owner`, named `name`.
static inline UnkBaseTriggerCollider* CreateCollider(UnkManager_7100863a8c* manager, void* owner,
                                                     base::global::CStrId name) {
    return reinterpret_cast<UnkBaseTriggerCollider*>(
        fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), owner, &name, 0));
}

void fn_7100a48fe0(void* self_, f32 angle, f32 a, f32 b, const base::math::CVector2D* dir) {
    UnkBaseTrigger* self = static_cast<UnkBaseTrigger*>(self_);
    if (self->collider) {
        fn_7100d46c60(Manager(), reinterpret_cast<UnkCollisionObject*>(self->collider));
        self->collider = nullptr;
    }
    UnkManager_7100863a8c* manager = Manager();
    self->collider = CreateCollider(manager, self, base::global::CStrId(self->owner->name));
    self->collider->vf_0x60(0);
    self->collider->vf_0x30(true);
    if (self->owner) {
        base::math::CVector2D position;
        {
            const f32* m = self->owner->transform.m;
            f32 x = m[3];
            f32 y = m[7];
            f32 z = m[11];
            base::math::CVector3D translation = {x, y, z};
            fn_710007b430(&position, &translation);
        }
        UnkRotatedShapeDesc_a48fe0 desc;
        desc.center = {position.x + dir->x, position.y + dir->y};
        desc.axis_x = {cosf(angle), sinf(angle)};
        desc.axis_y = {-sinf(angle), cosf(angle)};
        desc.size = {a, b};
        desc.angle = angle;
        desc.field_0x24 = 0;
        UnkRotatedShape_a48fe0* shape = static_cast<UnkRotatedShape_a48fe0*>(AllocateObject(0xd8, 5));
        fn_7100d68324(shape, &desc);
        self->shape = shape;
        fn_7100d36e24(reinterpret_cast<UnkTriggerCollider_b0058*>(self->collider), shape);
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->collider), true);
}
