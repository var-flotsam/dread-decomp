// CAutsharpAIComponent unit (tools/tu_map.py unit 572): rolls the owner's bone control as it walks: the roll
// angle grows by the distance covered over the owner's circumference, and the bone's matrix is rotated by it.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU399.h"
#include "game/UnkTU54.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/UnkXformNode.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutsharpOwner_b0117 {
    void** vtable;
    u8 pad_0x8[0x38 - 0x8];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    void* field_0x1f0;
    u8 pad_0x1f8[0x218 - 0x1f8];
    void* field_0x218;
    void* field_0x220;
    void* field_0x228;
    u8 pad_0x230[0x298 - 0x230];
    void* field_0x298;
    u8 pad_0x2a0[0x37c - 0x2a0];
    f32 radius;  // 0x37c
    u8 pad_0x380[0x18];
    void* field_0x398;
};
static_assert(__builtin_offsetof(UnkAutsharpOwner_b0117, field_0x398) == 0x398, "owner layout");

// The tuning object at +0x146d0: its vf_0xb0 gives a speed for the owner.
struct UnkAutsharpTuning_b0117 {
    void** vtable;
    u8 pad_0x8[0x530 - 0x8];
    f32 field_0x530;
    f32 field_0x534;
    f32 field_0x538;
    f32 field_0x53c;
    f32 field_0x540;
    f32 field_0x544;
    f32 field_0x548;

    f32 GetSpeed(UnkAutsharpOwner_b0117* owner) {
        return reinterpret_cast<f32 (*)(UnkAutsharpTuning_b0117*, UnkAutsharpOwner_b0117*)>(vtable[0xb0 / 8])(this,
                                                                                                              owner);
    }
};

struct UnkPair_b0117 {
    u64 first;
    u64 second;
};

struct UnkAutsharpAI_b0117 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkAutsharpOwner_b0117* owner;  // 0x30
    u8 pad_0x38[0x30];
    CVector3D* points;  // 0x68
    u32 point_count;    // 0x70
    u8 pad_0x74[0x20];
    u8 open;  // 0x94
    u8 pad_0x95[0x146d0 - 0x95];
    UnkAutsharpTuning_b0117* tuning;  // 0x146d0
    s32 state;                        // 0x146d8
    u8 pad_0x146dc[4];
    UnkPair_b0117 field_0x146e0;
    u8 link[0x18];       // 0x146f0
    bool field_0x14708;
    bool field_0x14709;
    bool field_0x1470a;
    bool field_0x1470b;
    bool field_0x1470c;
    u8 pad_0x1470d[3];
    f32 field_0x14710;
    f32 timer;  // 0x14714
    u8 pad_0x14718[8];
    f32 field_0x14720;
    f32 field_0x14724;
    f32 field_0x14728;
    f32 field_0x1472c;
    f32 field_0x14730;
    u8 pad_0x14734[8];
    bool field_0x1473c;
    u8 pad_0x1473d[0xb];
    bool field_0x14748;
    u8 pad_0x14749[3];
    CVector2D field_0x1474c;
    CVector3D field_0x14754;
    base::math::Vector3 field_0x14760;
    CVector2D field_0x1476c;
    CVector2D field_0x14774;
    u32 field_0x1477c;
    bool field_0x14780;
    u8 pad_0x14781[4];
    bool field_0x14785;
    u8 pad_0x14786[2];
    f32 field_0x14788;
    base::math::Vector3 field_0x1478c;
    u8 pad_0x14798[0x11];
    bool field_0x147a9;
    bool field_0x147aa;
    bool field_0x147ab;
};
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x147ab) == 0x147ab, "layout");
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x14785) == 0x14785, "layout");

struct UnkLookAtPosControl_b69;
bool fn_71002d603c(UnkLookAtPosControl_b69* self);
char* fn_71002e28d0(char* p0, char* p1);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);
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

static inline UnkBoneControl_l3ca6e4* FindBoneControl(UnkAutsharpAI_b0117* self) {
    UnkAnimTree_l3ca6e4* tree = static_cast<UnkAnimTree_l3ca6e4*>(self->owner->field_0x220);
    if (!tree)
        return nullptr;
    UnkBoneControl_l3ca6e4* control =
        reinterpret_cast<UnkBoneControl_l3ca6e4*>(fn_71002d57ac(tree->controls, g_unk_71726bee30));
    if (!control)
        return nullptr;
    return fn_710009d50c(control->vf_0x0(), fn_71002e2544()) ? control : nullptr;
}

void fn_71003ca6e4(UnkAutsharpAI_b0117* self, f32 dt, f32 speed) {
    UnkBoneControl_l3ca6e4* control = FindBoneControl(self);
    if (!control)
        return;

    f32 stride = self->field_0x14724;
    f32 circumference = self->owner->radius * 6.2831855f;
    f32 roll = fabsf(speed) * dt * stride / circumference * (self->field_0x14708 ? -3.1415927f : 3.1415927f);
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
        fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), control->key, matrix, 0);
    base::math::Matrix44 rotation = fn_7100078e54(angles.x, angles.y, angles.z);
    base::math::CopyMatrix(matrix, fn_71000127c8(rotation, *matrix));
    fn_71002e28d0(reinterpret_cast<char*>(control), reinterpret_cast<char*>(matrix));
    control->vf_0x78();
}
