// CAutsharpAIComponent unit (unit 572): rolls the owner's bone control as it walks, by the distance covered
// over the owner's circumference. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU399.h"
#include "game/UnkTU54.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

using base::math::CVector3D;

struct UnkLookAtPosControl_b69;
bool fn_71002d603c(UnkLookAtPosControl_b69* self);
char* fn_71002e28d0(char* p0, char* p1);
__attribute__((visibility("hidden"))) extern char g_unk_71726bee30[];

// The owner's animation tree (+0x220): its bone controls are registered at +0x40.
struct UnkAnimTree_l3ca6e4 {
    u8 pad_0x0[0x40];
    void* controls;
};

struct UnkAutsharpOwner_l3ca6e4 {
    u8 pad_0x0[0x220];
    UnkAnimTree_l3ca6e4* tree;  // 0x220
    void* model;                // 0x228
    u8 pad_0x230[0x37c - 0x230];
    f32 radius;  // 0x37c
};

// The bone control: its key at +0x50; vf_0x78 applies its matrix.
struct UnkBoneControl_l3ca6e4 {
    void** vtable;
    u8 pad_0x8[0x50 - 0x8];
    u8 key[8];  // 0x50

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkBoneControl_l3ca6e4*)>(vtable[0])(this);
    }
    void vf_0x78() { reinterpret_cast<void (*)(UnkBoneControl_l3ca6e4*)>(vtable[0x78 / 8])(this); }
};

struct UnkAutsharpAI_l3ca6e4 {
    u8 pad_0x0[0x30];
    UnkAutsharpOwner_l3ca6e4* owner;  // 0x30
    u8 pad_0x38[0x14708 - 0x38];
    bool reversed;  // 0x14708
    u8 pad_0x14709[0x14724 - 0x14709];
    f32 stride;  // 0x14724
    u8 pad_0x14728[0x14754 - 0x14728];
    CVector3D angles;  // 0x14754
};
static_assert(__builtin_offsetof(UnkAutsharpAI_l3ca6e4, angles) == 0x14754, "layout");

inline UnkBoneControl_l3ca6e4* FindBoneControl(UnkAutsharpAI_l3ca6e4* self) {
    UnkAnimTree_l3ca6e4* tree = self->owner->tree;
    if (!tree)
        return nullptr;
    UnkBoneControl_l3ca6e4* control =
        reinterpret_cast<UnkBoneControl_l3ca6e4*>(fn_71002d57ac(tree->controls, g_unk_71726bee30));
    if (!control)
        return nullptr;
    return fn_710009d50c(control->vf_0x0(), fn_71002e2544()) ? control : nullptr;
}

inline void RotateMatrix(base::math::Matrix44* matrix, const CVector3D& angles) {
    base::math::CopyMatrix(matrix, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *matrix));
}

void fn_71003ca6e4(UnkAutsharpAI_l3ca6e4* self, f32 dt, f32 speed) {
    UnkBoneControl_l3ca6e4* control = FindBoneControl(self);
    if (!control)
        return;

    f32 circumference = self->owner->radius * 6.2831855f;
    f32 roll = fabsf(speed) * dt * self->stride / circumference * (self->reversed ? -3.1415927f : 3.1415927f);
    CVector3D& angles = self->angles;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = roll;
    {
        base::math::Vector3 wrapped = WrapAngles3ToPi(reinterpret_cast<const base::math::Vector3*>(&angles));
        angles.x = wrapped.x;
        angles.y = wrapped.y;
        angles.z = wrapped.z;
    }

    UnkWaterLevel_b57 level = fn_71002e2958(reinterpret_cast<UnkWaterEntry_b57*>(control));
    base::math::Matrix44* matrix = reinterpret_cast<base::math::Matrix44*>(&level);
    if (!fn_71002d603c(reinterpret_cast<UnkLookAtPosControl_b69*>(control)))
        fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->model), control->key, matrix, 0);
    RotateMatrix(matrix, angles);
    fn_71002e28d0(reinterpret_cast<char*>(control), reinterpret_cast<char*>(matrix));
    control->vf_0x78();
}
