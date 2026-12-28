// CAutsharpAIComponent unit (unit 572): rolls the owner's bone control as it walks, by the distance covered
// over the owner's circumference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAutsharpAI_b0117.h"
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

inline UnkBoneControl_l3ca6e4* FindBoneControl_l3ca6e4(UnkAutsharpAI_b0117* self) {
    UnkAnimTree_l3ca6e4* tree = static_cast<UnkAnimTree_l3ca6e4*>(self->owner->field_0x220);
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

void fn_71003ca6e4(UnkAutsharpAI_b0117* self, f32 dt, f32 speed) {
    UnkBoneControl_l3ca6e4* control = FindBoneControl_l3ca6e4(self);
    if (!control)
        return;

    f32 circumference = self->owner->radius * 6.2831855f;
    f32 roll = fabsf(speed) * dt * self->field_0x14724 / circumference * (self->field_0x14708 ? -3.1415927f : 3.1415927f);
    CVector3D& angles = self->field_0x14754;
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
        fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), control->key, matrix, 0);
    RotateMatrix(matrix, angles);
    fn_71002e28d0(reinterpret_cast<char*>(control), reinterpret_cast<char*>(matrix));
    control->vf_0x78();
}
