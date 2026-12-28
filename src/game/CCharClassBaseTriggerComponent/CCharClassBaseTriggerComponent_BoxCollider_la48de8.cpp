// CCharClassBaseTriggerComponent's unit: replaces the trigger's collider with a new one shaped as an
// axis-aligned box.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/CCollider.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkEntry.h"

struct UnkLiquidPoolSet_ovb0075;
namespace base::math { struct Vector3; }
struct UnkTriggerCollider_b0058;

// The trigger's collider: configured through its vtable.
struct Unk2_7100a48de8 {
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
};

struct Unk0_7100a48de8 {
    u8 pad_0x0[0x30];
    base::global::CStrId field_0x30;  // 0x30
};

struct UnkTrigger_7100a48de8 {
    u8 pad_0x0[0x30];
    Unk0_7100a48de8* field_0x30;  // 0x30
    u8 pad_0x38[0x50];
    Unk2_7100a48de8* field_0x88;  // 0x88
    UnkCollisionShape* field_0x90;  // 0x90
};

struct Unk1_7100a48de8 {
    base::math::CVector3D field_0x0;  // 0x0
    base::math::CVector3D field_0xc;  // 0xc
};

static inline UnkManager_7100863a8c* Manager_7100a48de8() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// Has the manager create a collider for `owner` under `name`.
static inline Unk2_7100a48de8* CreateCollider_7100a48de8(UnkManager_7100863a8c* manager, void* owner,
                                                         base::global::CStrId name) {
    return reinterpret_cast<Unk2_7100a48de8*>(
        fn_71007e44b8(reinterpret_cast<UnkStruct_71007e44b8*>(manager), owner, &name, 0));
}

// Replaces the collider with a new one named after the actor, shaped as the box of `size` around `center`.
void fn_7100a48de8(UnkLiquidPoolSet_ovb0075* self_, const base::math::Vector3* size_, const base::math::Vector3* center_) {
    UnkTrigger_7100a48de8* self = reinterpret_cast<UnkTrigger_7100a48de8*>(self_);
    const base::math::CVector3D& size = *reinterpret_cast<const base::math::CVector3D*>(size_);
    const base::math::CVector3D& center = *reinterpret_cast<const base::math::CVector3D*>(center_);
    if (self->field_0x88) {
        fn_7100d46c60(Manager_7100a48de8(), reinterpret_cast<UnkCollisionObject*>(self->field_0x88));
        self->field_0x88 = nullptr;
    }
    UnkManager_7100863a8c* manager = Manager_7100a48de8();
    self->field_0x88 = CreateCollider_7100a48de8(manager, self, base::global::CStrId(self->field_0x30->field_0x30));
    self->field_0x88->vf_0x60(0);
    self->field_0x88->vf_0x30(true);
    if (self->field_0x30) {
        f32 hx = size.x * 0.5f;
        f32 hy = size.y * 0.5f;
        f32 hz = size.z * 0.5f;
        Unk1_7100a48de8 box;
        box.field_0x0 = {center.x - hx, center.y - hy, center.z - hz};
        box.field_0xc = {hx + center.x, hy + center.y, hz + center.z};
        UnkCollisionShape* shape = static_cast<UnkCollisionShape*>(AllocateObject(0xc0, 5));
        UnkBox2D box2d;
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&box2d.x0), &box.field_0x0);
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&box2d.x1), &box.field_0xc);
        fn_7100d5e1f8(shape, &box2d);
        self->field_0x90 = shape;
        fn_7100d36e24(reinterpret_cast<UnkTriggerCollider_b0058*>(self->field_0x88), shape);
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->field_0x88), true);
}
