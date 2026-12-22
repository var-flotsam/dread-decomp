// CFulmiteBellyMineAIComponent unit: spins the owner's bone control about Z by the angle the mine has rolled
// over the owner's circumference, signed by its facing. Names and layouts are placeholders.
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
__attribute__((visibility("hidden"))) extern char g_unk_71726e4758[];

// The owner's animation tree (+0x220): its bone controls are registered at +0x40.
struct UnkAnimTree_l57d518 {
    u8 pad_0x0[0x40];
    void* controls;
};

struct UnkMineOwner_l57d518 {
    u8 pad_0x0[0x220];
    UnkAnimTree_l57d518* tree;  // 0x220
    void* model;                // 0x228
    u8 pad_0x230[0x37c - 0x230];
    f32 radius;  // 0x37c
};

// The bone control: its key at +0x50; vf_0x78 applies its matrix.
struct UnkBoneControl_l57d518 {
    void** vtable;
    u8 pad_0x8[0x50 - 0x8];
    u8 key[8];  // 0x50

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkBoneControl_l57d518*)>(vtable[0])(this);
    }
    void vf_0x78() { reinterpret_cast<void (*)(UnkBoneControl_l57d518*)>(vtable[0x78 / 8])(this); }
};

struct UnkMineSource_l57d518 {
    u8 pad_0x0[0x1d8];
    base::math::Vector3 position;  // 0x1d8
};

struct UnkMineSpin_l57d518 {
    UnkMineSource_l57d518* source;
    u8 pad_0x8[0x38 - 0x8];
    base::math::Vector3 position;  // 0x38
    u8 pad_0x44[0x48 - 0x44];
    f32 facing;  // 0x48
    u8 pad_0x4c[0x7c - 0x4c];
    CVector3D angles;  // 0x7c
};
static_assert(__builtin_offsetof(UnkMineSpin_l57d518, angles) == 0x7c, "layout");

struct UnkFulmiteBellyMine_l57d518 {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57d518* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMineSpin_l57d518 spin;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkFulmiteBellyMine_l57d518, spin) == 0x146c8, "layout");

inline UnkBoneControl_l57d518* FindBoneControl(UnkFulmiteBellyMine_l57d518* self) {
    UnkAnimTree_l57d518* tree = self->owner->tree;
    if (!tree)
        return nullptr;
    UnkBoneControl_l57d518* control =
        reinterpret_cast<UnkBoneControl_l57d518*>(fn_71002d57ac(tree->controls, g_unk_71726e4758));
    if (!control)
        return nullptr;
    return fn_710009d50c(control->vf_0x0(), fn_71002e2544()) ? control : nullptr;
}

inline void RotateMatrix_l57d518(base::math::Matrix44* matrix, const CVector3D& angles) {
    base::math::CopyMatrix(matrix, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *matrix));
}

void fn_710057d518(UnkFulmiteBellyMine_l57d518* self, f32 distance) {
    UnkBoneControl_l57d518* control = FindBoneControl(self);
    if (!control)
        return;

    UnkMineSpin_l57d518& spin = self->spin;
    f32 circumference = self->owner->radius * 6.2831855f;
    spin.position = spin.source->position;
    f32 roll = fabsf(spin.position.x) * distance / circumference * (spin.facing > 0.0f ? -3.1415927f : 3.1415927f);
    CVector3D& angles = spin.angles;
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
    RotateMatrix_l57d518(matrix, angles);
    fn_71002e28d0(reinterpret_cast<char*>(control), reinterpret_cast<char*>(matrix));
    control->vf_0x78();
}
