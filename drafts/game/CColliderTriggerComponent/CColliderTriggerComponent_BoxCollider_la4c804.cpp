// CColliderTriggerComponent's unit (tools/tu_map.py unit 1564): rebuilds the trigger's collider as a 2D
// box of the given size centred on the owning actor. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

// The trigger's logic-shape reference (+0x428): the property it is read from (+0x430), whether it
// is resolved (+0x458: 1 to resolve, 2 resolved) and the weak handle it resolved to (+0x460).
struct UnkColliderTriggerRef_b0058 {
    void** vtable;
    u8 source[0x30 - 0x8];  // 0x430
    s32 state;  // 0x458
    u8 pad_0x45c[4];
    base::CountedRef handle;  // 0x460
};

// The trigger's collider: created by the collision manager, then configured through its vtable.
struct UnkTriggerCollider_b0058 {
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
    virtual void vf_0x60(bool on);
};

// The owning actor: its name.
struct UnkTriggerActor_b0058 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
};

struct UnkColliderTrigger_b0058 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_b0058* owner;  // 0x30
    u8 pad_0x38[0x58 - 0x38];
    UnkTriggerCollider_b0058* collider;  // 0x58
    u8 pad_0x60[0x428 - 0x60];
    UnkColliderTriggerRef_b0058 shape_ref;  // 0x428
};
static_assert(__builtin_offsetof(UnkColliderTrigger_b0058, shape_ref.handle) == 0x460, "layout");

// The owning actor as placed in the world: its 3x4 transform follows the name.
struct UnkPlacedActor_la4c804 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38, the translation in column 3
};

struct UnkManager_7100863a8c;
struct UnkCollisionObject;
struct UnkStruct_71007e44b8;
struct UnkObj_71007e44b8;

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// A box given by its centre and half its size.
struct UnkBox3D_la4c804 {
    base::math::CVector3D min;
    base::math::CVector3D max;
    UnkBox3D_la4c804(f32 x, f32 y, f32 z, f32 half_x, f32 half_y, f32 half_z) {
        min.x = x - half_x;
        min.y = y - half_y;
        min.z = z - half_z;
        max.x = x + half_x;
        max.y = y + half_y;
        max.z = z + half_z;
    }
};

// The box seen from the front: each corner projected onto the XY plane.
struct UnkBox2D_la4c804 {
    base::math::CVector2D min;
    base::math::CVector2D max;
    UnkBox2D_la4c804(const base::math::CVector3D& lower, const base::math::CVector3D& upper) {
        fn_710007b430(&min, &lower);
        fn_710007b430(&max, &upper);
    }
};

void fn_7100a4c804(UnkColliderTrigger_b0058* self, const base::math::CVector3D* size) {
    if (self->collider) {
        fn_7100d46c60(Manager(), reinterpret_cast<UnkCollisionObject*>(self->collider));
        self->collider = nullptr;
    }
    UnkManager_7100863a8c* manager = Manager();
    {
        base::global::CStrId name(self->owner->name);
        self->collider = reinterpret_cast<UnkTriggerCollider_b0058*>(
            fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), self, &name, 0));
    }
    self->collider->vf_0x60(false);
    self->collider->vf_0x30(true);

    const f32 half_x = size->x * 0.5f;
    const f32 half_y = size->y * 0.5f;
    const f32 half_z = size->z * 0.5f;
    const UnkPlacedActor_la4c804* actor = reinterpret_cast<const UnkPlacedActor_la4c804*>(self->owner);
    UnkBox3D_la4c804 box3(actor->transform[0][3], actor->transform[1][3], actor->transform[2][3], half_x, half_y,
                          half_z);

    UnkCollisionShape* shape = static_cast<UnkCollisionShape*>(AllocateObject(0xc0, 5));
    UnkBox2D_la4c804 box2(box3.min, box3.max);
    fn_7100d5e1f8(shape, reinterpret_cast<const UnkBox2D*>(&box2));
    fn_7100d36e24(self->collider, shape);
}
