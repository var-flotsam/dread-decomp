// CCharClassLiquidPoolComponent's unit: turns the pool solid or back to liquid, moving the owner and the
// collider, switching the model's resources and tagging the navigation item.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU372.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkResourceSlots_l199854;
bool fn_7100199854(UnkResourceSlots_l199854* self, const CFilePathStrId& path, u32 index);

struct UnkLiquidPoolResources_l902624 {
    u8 pad_0x0[0x78];
    UnkResourceSlots_l199854* slots;  // 0x78
};

struct UnkLiquidPoolScene_l902624 {
    u8 pad_0x0[0x138];
    UnkLiquidPoolResources_l902624* resources;  // 0x138
};

struct UnkLiquidPoolModel_l902624 {
    u8 pad_0x0[0x50];
    UnkLiquidPoolScene_l902624* scene;  // 0x50
};

struct UnkLiquidPoolOwner_l902624 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x194];
    UnkLiquidPoolModel_l902624* model;  // 0x228
    u8 pad_0x230[0x180];
    bool moved;  // 0x3b0

    void MoveBy(const base::math::Vector3& d) {
        f32 x = xform.m[0][3] + d.x;
        f32 y = xform.m[1][3] + d.y;
        f32 z = xform.m[2][3] + d.z;
        xform.m[0][3] = x;
        xform.m[1][3] = y;
        xform.m[2][3] = z;
        moved = true;
    }

    void MoveByY(f32 dy) {
        xform.m[1][3] += dy;
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkLiquidPoolOwner_l902624, model) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkLiquidPoolOwner_l902624, moved) == 0x3b0, "layout");

struct UnkLiquidPoolCollider_l902624 {
    virtual void vf_0x00();
    virtual void vf_0x08();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void SetMode(u32 mode);                                   // 0x60
    virtual void vf_0x68();
    virtual const base::math::Matrix44* GetTransform();               // 0x70
    virtual void SetTransform(const base::math::Matrix44* transform);  // 0x78
};

struct UnkLiquidPoolSolid_l902624 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkLiquidPoolOwner_l902624* owner;  // 0x30
    u8 pad_0x38[0x50];
    UnkLiquidPoolCollider_l902624* collider;   // 0x88
    UnkLiquidPoolCollider_l902624* companion;  // 0x90
    u8 pad_0x98[0xb78];
    bool solid;  // 0xc10
    u8 pad_0xc11[0xf];
    CFilePathStrId liquid_off;  // 0xc20: slot 0 when the pool turns liquid
    CFilePathStrId liquid_on;   // 0xc28
    CFilePathStrId solid_off;   // 0xc30
    CFilePathStrId solid_on;    // 0xc38

    // Moves the collider's transform by `d`.
    void MoveColliderBy(const base::math::Vector3& d) {
        base::math::Matrix44 m;
        base::math::CopyMatrix(&m, *collider->GetTransform());
        m.m[3] += d.x;
        m.m[7] += d.y;
        m.m[11] += d.z;
        collider->SetTransform(&m);
    }

    void MoveColliderByY(f32 dy) {
        base::math::Matrix44 m;
        base::math::CopyMatrix(&m, *collider->GetTransform());
        m.m[7] += dy;
        collider->SetTransform(&m);
    }

    void vf_0x228(bool value) {
        reinterpret_cast<void (*)(UnkLiquidPoolSolid_l902624*, bool)>(vtable[0x228 / 8])(this, value);
    }
};
static_assert(__builtin_offsetof(UnkLiquidPoolSolid_l902624, solid) == 0xc10, "layout");
static_assert(__builtin_offsetof(UnkLiquidPoolSolid_l902624, solid_on) == 0xc38, "layout");

void fn_7100902624(UnkLiquidPoolSolid_l902624* self, bool solid) {
    if (self->solid == solid || !self->collider)
        return;
    self->solid = solid;
    self->vf_0x228(solid);

    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    UnkTracker_71008618cc* tracker =
        scenario ? static_cast<UnkTracker_71008618cc*>(scenario->field_0x820) : nullptr;
    if (solid) {
        const base::math::Vector3 lift(0.0f, 25.0f, 0.0f);
        self->collider->SetMode(0x40b);
        self->owner->MoveBy(lift);
        self->MoveColliderBy(lift);
        if (UnkLiquidPoolCollider_l902624* companion = self->companion)
            companion->SetMode(1);
        fn_7100d59994(tracker, reinterpret_cast<ReflectedObject*>(self->collider));
        if (UnkLiquidPoolOwner_l902624* owner = self->owner) {
            if (owner->model) {
                if (UnkLiquidPoolScene_l902624* scene = owner->model->scene) {
                    if (self->solid_off.data != &g_file_path_pool->empty)
                        fn_7100199854(scene->resources->slots, self->solid_off, 0);
                    if (self->solid_on.data != &g_file_path_pool->empty)
                        fn_7100199854(scene->resources->slots, self->solid_on, 1);
                }
            }
        }
    } else {
        const f32 drop = -25.0f;
        self->owner->MoveByY(drop);
        self->MoveColliderByY(drop);
        self->collider->SetMode(0);
        if (UnkLiquidPoolCollider_l902624* companion = self->companion)
            companion->SetMode(0);
        fn_7100d5abfc(tracker, reinterpret_cast<UnkStruct_7100861148_Collider*>(self->collider));
        if (UnkLiquidPoolOwner_l902624* owner = self->owner) {
            if (owner->model) {
                if (UnkLiquidPoolScene_l902624* scene = owner->model->scene) {
                    if (self->liquid_off.data != &g_file_path_pool->empty)
                        fn_7100199854(scene->resources->slots, self->liquid_off, 0);
                    if (self->liquid_on.data != &g_file_path_pool->empty)
                        fn_7100199854(scene->resources->slots, self->liquid_on, 1);
                }
            }
        }
    }

    if (void* nav = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner))) {
        if (solid) {
            static CStrId s_solid("solid", true);
            fn_71009c0f1c(nav, s_solid.data->Key());
        } else {
            static CStrId s_liquid("liquid", true);
            fn_71009c0f1c(nav, s_liquid.data->Key());
        }
    }
}
