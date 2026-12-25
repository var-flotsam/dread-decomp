// CGobblerAIComponent's unit: fits a collider's box between two model nodes (their x span, from 100
// below the first to 100 above the second) and enables the collider when both nodes are found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

struct UnkGobblerBounds_l5821e4 {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;
};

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
    UnkGobblerBounds_l5821e4 bounds;  // 0xa8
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

// Whether the node was found; its transform goes to `out`, the identity until then.
static inline bool FindNode_l5821e4(UnkEntity* model, const char* key, Matrix44* out) {
    *out = Matrix44{};
    out->m[15] = 1.0f;
    out->m[10] = 1.0f;
    out->m[5] = 1.0f;
    out->m[0] = 1.0f;
    return fn_71011735e8(model, key, out, 0);
}

// Sets the box's extent and has it update.
static inline void SetBox_l5821e4(UnkGobblerShape_l5821e4* box, const UnkGobblerBounds_l5821e4& bounds) {
    box->bounds = bounds;
    box->vf_0x80();
}

void fn_71005821e4(UnkGobblerAIComponent_l5821e4* self) {
    UnkEntity* model = self->actor->model;
    UnkCollisionContainer* collision = self->actor->collision;
    if (!model || !collision)
        return;
    auto* collider = reinterpret_cast<UnkGobblerCollider_l5821e4*>(fn_71008640a4(collision, &g_unk_71726e5138));
    if (!collider)
        return;

    Matrix44 first;
    bool found_first = FindNode_l5821e4(model, g_unk_7101649fb0, &first);
    Matrix44 second;
    bool found_second = FindNode_l5821e4(model, g_unk_7101649fb8, &second);
    bool found = false;
    if (found_first && found_second) {
        CVector2D a;
        {
            CVector3D position = {first.m[3], first.m[7], first.m[11]};
            fn_710007b430(&a, &position);
        }
        CVector2D b;
        {
            CVector3D position = {second.m[3], second.m[7], second.m[11]};
            fn_710007b430(&b, &position);
        }
        UnkGobblerBounds_l5821e4 bounds;
        bounds.left = fminf(a.x, b.x);
        bounds.bottom = a.y - 100.0f;
        bounds.right = fmaxf(a.x, b.x);
        bounds.top = b.y + 100.0f;
        UnkGobblerShape_l5821e4* shape = collider->shape;
        SetBox_l5821e4(shape->vf_0x18() == 4 ? shape : nullptr, bounds);
        collider->vf_0x48();
        found = true;
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), found);
}
