// CCharClassLiquidPoolComponent (unit 1394): sets the pool's fill ratio, scaling its model and raising
// its box shape to match, and switches everything off once the pool is empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CActorComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU127.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLiquidModel_l900928 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkLiquidModelComponent_l900928 {
    u8 pad_0x0[0x50];
    UnkLiquidModel_l900928* model;
};

struct UnkLiquidOwner_l900928 {
    u8 pad_0x0[0x228];
    UnkLiquidModelComponent_l900928* model_component;  // 0x228
    u8 pad_0x230[0x70];
    UnkStruct_710024fa0c* component_0x2a0;
};

struct UnkBox3_l900928 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

// Two floats copied word by word, as base::math::Vector3 copies its three.
struct UnkVec2_l900928 {
    f32 x, y;
    UnkVec2_l900928() {}
    UnkVec2_l900928(const UnkVec2_l900928& other) { *this = other; }
    UnkVec2_l900928& operator=(const UnkVec2_l900928& other) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&other)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&other)[1];
        return *this;
    }
};

struct UnkRect_l900928 {
    UnkVec2_l900928 min;
    UnkVec2_l900928 max;
};

struct UnkLiquidShape_l900928 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    virtual void vf_0x20();
    virtual UnkBox3_l900928 GetBox(void* data);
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
    virtual void OnChanged();

    u8 data_0x8[0xa0];
    UnkRect_l900928 rect;  // 0xa8

    void SetRect(const UnkRect_l900928& value) {
        rect.max = value.max;
        rect.min = value.min;
        OnChanged();
    }
};

struct UnkLiquidCollider_l900928 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void Update();
};

struct UnkLiquidPool_l900928 {
    virtual void vf_0x0();

    u8 pad_0x8[0x28];
    UnkLiquidOwner_l900928* owner;  // 0x30
    u8 pad_0x38[0x50];
    UnkLiquidCollider_l900928* collider;  // 0x88
    UnkLiquidShape_l900928* shape;        // 0x90
    u8 pad_0x98[0xba8];
    UnkLiquidModel_l900928* model;  // 0xc40
    u8 pad_0xc48[0x2c];
    f32 height;  // 0xc74

    UnkLiquidModel_l900928* GetModel() {
        if (model == nullptr) {
            if (owner != nullptr && owner->model_component != nullptr) {
                model = owner->model_component->model;
            } else {
                model = nullptr;
            }
        }
        return model;
    }
};

struct UnkLiquidPoolVt_l900928 {
    void* slots[0x41];
    void (*SetEnabled)(UnkLiquidPool_l900928* self, bool enabled);
};

// The rectangle with its top `height` above its bottom.
static inline UnkRect_l900928 WithHeight(UnkRect_l900928 rect, f32 height) {
    rect.max.y = height + rect.min.y;
    return rect;
}

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

struct UnkLiquidPoolLevel;

void fn_7100900928(UnkLiquidPoolLevel* pool, f32 fill) {
    UnkLiquidPool_l900928* self = reinterpret_cast<UnkLiquidPool_l900928*>(pool);
    UnkLiquidModel_l900928* model = self->GetModel();
    if (model == nullptr) {
        return;
    }

    base::math::Vector3 scale = model->xform.GetScale();
    scale.y = fill;
    fn_71001435f0(reinterpret_cast<UnkModel*>(self->model), &scale);

    UnkLiquidShape_l900928* shape = self->shape;
    s32 kind = shape->GetKind();
    if (shape != nullptr && kind == 4) {
        UnkRect_l900928 rect;
        UnkBox3_l900928 box = shape->GetBox(shape->data_0x8);
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&rect.min), &box.min);
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&rect.max), &box.max);
        f32 height = self->height * fill;
        rect = WithHeight(rect, height);
        shape->SetRect(rect);
        self->collider->Update();
    }

    if ((IsNear(fill, 1.0f) || IsNear(fill, 0.0f)) && IsNear(fill, 0.0f)) {
        (*reinterpret_cast<UnkLiquidPoolVt_l900928**>(self))->SetEnabled(self, false);
        if (self->collider != nullptr) {
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->collider), false);
            if (self->owner->component_0x2a0 != nullptr) {
                fn_710024fa0c(self->owner->component_0x2a0, false);
            }
        }
        if (self->model != nullptr) {
            fn_710014364c(reinterpret_cast<UnkModel*>(self->model), 0);
        }
        if (self->owner->model_component != nullptr) {
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self->owner->model_component), false);
        }
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);
    }
}
