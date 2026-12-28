#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

// CAutsharpAIComponent as its patrol and walk code reads it. Names and layouts are placeholders.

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
    bool field_0x54c;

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
    base::math::CVector3D* points;  // 0x68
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
    f32 field_0x14734;
    f32 field_0x14738;
    bool field_0x1473c;
    u8 pad_0x1473d[3];
    f32 field_0x14740;
    f32 field_0x14744;
    bool field_0x14748;
    u8 pad_0x14749[3];
    base::math::CVector2D field_0x1474c;
    base::math::CVector3D field_0x14754;
    base::math::Vector3 field_0x14760;
    base::math::CVector2D field_0x1476c;
    base::math::CVector2D field_0x14774;
    u32 field_0x1477c;
    bool field_0x14780;
    u8 pad_0x14781[4];
    bool field_0x14785;
    u8 pad_0x14786[2];
    f32 field_0x14788;
    base::math::Vector3 field_0x1478c;
    f32 field_0x14798;
    base::math::Vector3 field_0x1479c;
    bool field_0x147a8;
    bool field_0x147a9;
    bool field_0x147aa;
    bool field_0x147ab;
};
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x147ab) == 0x147ab, "layout");
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x14785) == 0x14785, "layout");

bool fn_71003caa58(UnkAutsharpAI_b0117* self);
void fn_71003ca118(UnkAutsharpAI_b0117* self, f32 dt);
void fn_71003ca6e4(UnkAutsharpAI_b0117* self, f32 dt, f32 speed);
void fn_71003ca8a8(UnkAutsharpAI_b0117* self, f32 dt);
void fn_71003cb148(UnkAutsharpAI_b0117* self);
