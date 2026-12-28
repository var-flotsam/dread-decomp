// CGroundShockerAIComponent's unit: finds (or creates) the owner's ground collider and, when the model reports a
// ground point below the owner, spans the collider's box from that point up to the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern char g_unk_71726e88d0[];
extern u8 g_unk_710164a090;  // reached through the GOT

struct UnkShockerOwner_l5a4610 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    void* model;  // 0x228
    u8 pad_0x230[0x2a0 - 0x230];
    UnkCollisionContainer* container;  // 0x2a0
};

struct UnkShockerSelf_l5a4610 {
    u8 pad_0x0[0x30];
    UnkShockerOwner_l5a4610* owner;  // 0x30
    u8 pad_0x38[0x14700 - 0x38];
    u32 state;  // 0x14700
};

struct UnkShockerShape_l5a4610 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // 0x18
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void Apply();  // 0x80

    u8 pad_0x8[0xa0];
    f32 left;    // 0xa8
    f32 bottom;  // 0xac
    f32 right;   // 0xb0
    f32 top;     // 0xb4
};

struct UnkShockerCollider_l5a4610 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Activate();  // 0x48

    u8 pad_0x8[0x150];
    UnkShockerShape_l5a4610* shape;  // 0x158
};

struct UnkShockerPoint_l5a4610 {
    f32 x, y, z;

    UnkShockerPoint_l5a4610() : x(0.0f), y(0.0f), z(0.0f) {}
};

using UnkShockerCreate_l5a4610 = UnkCollisionObject* (*)(UnkCollisionContainer*, const CStrId*, const CStrId*,
                                                        const CStrId*, const CStrId*, u32, u32, u32, u64, s32, u64,
                                                        s32, u64, s32, bool, bool, bool);

// CLEANUP(steering): offset-form: the container's virtual call and the ids read from their table by offset
void fn_71005a4610(UnkShockerSelf_l5a4610* self) {
    UnkCollisionContainer* container = self->owner->container;
    if (!container)
        return;
    const CStrId* name = reinterpret_cast<const CStrId*>(g_unk_71726e88d0);
    UnkCollisionObject* object = fn_71008640a4(container, name);
    if (!object) {
        container = self->owner->container;
        const CStrId* type = &GameManagerIdTable().field_0x628;
        object = reinterpret_cast<UnkShockerCreate_l5a4610>((*reinterpret_cast<void***>(container))[0x168 / 8])(
            container, name, reinterpret_cast<const CStrId*>(g_unk_71726e88d0 + 8), &CStrId::Empty(), type, 0x1100,
            0, 0, 0, -1, 0, -1, 0, -1, false, false, true);
        if (!object)
            return;
    }
    bool placed = false;
    if (self->state >= 1 && self->state <= 7) {
        UnkShockerPoint_l5a4610 ground;
        UnkShockerOwner_l5a4610* owner = self->owner;
        if (owner->model) {
            f32 owner_x = owner->xform.m[0][3];
            f32 owner_y = owner->xform.m[1][3];
            if (fn_710117364c(owner->model, reinterpret_cast<const u64*>(&g_unk_710164a090),
                              reinterpret_cast<UnkGrappleAnswer_b50*>(&ground))) {
                f32 bottom = ground.y - 5.0f;
                ground.y = bottom;
                if (owner_y - bottom > 0.0f) {
                    base::math::CVector2D origin;
                    auto tmp2 = __builtin_fminf(ground.x, owner_x);
                    auto tmp = __builtin_fmaxf(ground.x, owner_x);
                    f32 left = tmp2 - 5.0f;
                    UnkShockerCollider_l5a4610* collider = reinterpret_cast<UnkShockerCollider_l5a4610*>(object);
                    f32 right = tmp + 5.0f;
                    base::math::Vector3 translation = self->owner->xform.GetTranslation();
                    fn_710007b430(&origin, reinterpret_cast<const base::math::CVector3D*>(&translation));
                    UnkShockerShape_l5a4610* shape = collider->shape;
                    f32 box_top = owner_y - origin.y;
                    f32 box_right = right - origin.x;
                    f32 box_left = left - origin.x;
                    f32 box_bottom = bottom - origin.y;
                    box_right = right - origin.x;
                    auto y = origin.y;
                    box_top = owner_y - y;
                    UnkShockerShape_l5a4610* box = shape->GetKind() == 4 ? shape : nullptr;
                    box->left = box_left;
                    box->bottom = box_bottom;
                    box->right = box_right;
                    box->top = box_top;
                    box->Apply();
                    collider->Activate();
                    placed = true;
                }
            }
        }
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), placed);
}
