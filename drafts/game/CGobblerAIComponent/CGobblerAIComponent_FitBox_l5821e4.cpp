// CGobblerAIComponent's unit: fits a collider's box between two model nodes (their x span, from 100
// below the first to 100 above the second) and enables the collider when both nodes are found.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726e5138;  // the collider's name
extern char g_unk_7101649fb0[];                                                        // the first node's key
extern char g_unk_7101649fb8[];                                                        // the second node's key

// The collider's shape: slot 0x18 answers its kind (4 for a box).
struct UnkGobblerShape_l5821e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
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
    virtual void vf_0x80();  // applies the new box
    u8 pad_0x8[0xa0];
    f32 left;    // 0xa8
    f32 bottom;  // 0xac
    f32 right;   // 0xb0
    f32 top;     // 0xb4

    void SetBounds(f32 l, f32 b, f32 r, f32 t) {
        left = l;
        bottom = b;
        right = r;
        top = t;
    }
};

struct UnkGobblerCollider_l5821e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();  // refreshes after a shape change
    u8 pad_0x8[0x150];
    UnkGobblerShape_l5821e4* shape;  // 0x158
};

struct UnkGobblerActor_l5821e4 {
    u8 pad_0x0[0x228];
    UnkEntity* model;  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkGobblerAIComponent_l5821e4 {
    u8 pad_0x0[0x30];
    UnkGobblerActor_l5821e4* actor;  // 0x30
};

static inline void SetIdentity(Matrix44& m) {
    m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
}

void fn_71005821e4(UnkGobblerAIComponent_l5821e4* self) {
    UnkGobblerActor_l5821e4* actor = self->actor;
    UnkEntity* model = actor->model;
    UnkCollisionContainer* collision = actor->collision;
    if (!model || !collision)
        return;
    UnkGobblerCollider_l5821e4* collider =
        reinterpret_cast<UnkGobblerCollider_l5821e4*>(fn_71008640a4(collision, &g_unk_71726e5138));
    if (!collider)
        return;

    Matrix44 first;
    SetIdentity(first);
    bool found_first = fn_71011735e8(model, g_unk_7101649fb0, &first, 0);
    Matrix44 second;
    SetIdentity(second);
    bool found_second = fn_71011735e8(model, g_unk_7101649fb8, &second, 0);

    if (!found_first || !found_second) {
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), false);
        return;
    }
    {
        CVector2D a;
        CVector3D v;
        CVector2D b;
        v = {first.m[3], first.m[7], first.m[11]};
        fn_710007b430(&a, &v);
        v = {second.m[3], second.m[7], second.m[11]};
        fn_710007b430(&b, &v);

        UnkGobblerShape_l5821e4* shape = collider->shape;
        f32 left = fminf(a.x, b.x);
        f32 bottom = a.y - 100.0f;
        f32 right = fmaxf(a.x, b.x);
        f32 top = b.y + 100.0f;
        UnkGobblerShape_l5821e4* box = shape->vf_0x18() == 4 ? shape : nullptr;
        box->SetBounds(left, bottom, right, top);
        box->vf_0x80();
        collider->vf_0x48();
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
}
