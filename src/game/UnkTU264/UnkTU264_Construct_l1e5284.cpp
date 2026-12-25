// Unit 264: constructor of the shadowmap vector light pass's owner (fn_71001e54e4 renders it): a viewport,
// an identity matrix and two empty arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

extern void* g_unk_7101a1eae8[];

struct UnkLightVec3_l1e5284 {
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
};

struct UnkLightViewport_l1e5284 {
    u32 x = 0;
    u32 y = 0;
    u32 width = 0;
    u32 height = 0;
    f32 near_depth = 0.0f;
    f32 far_depth = 1.0f;
};

struct UnkIdentityMatrix_l1e5284 : base::math::Matrix44 {
    UnkIdentityMatrix_l1e5284() : Matrix44() {
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
};

struct UnkLightPass_l1e5284 {
    void** vtable;  // 0x0
    bool field_0x8 = true;
    bool field_0x9 = true;
    void* field_0x10 = nullptr;
    void* field_0x18 = nullptr;
    u32 field_0x20 = 0;
    u8 pad_0x24[4];
    UnkLightVec3_l1e5284 field_0x28;
    u8 pad_0x34[4];
    UnkLightVec3_l1e5284 field_0x38;
    void* field_0x48 = nullptr;
    u32 field_0x50 = 0;
    UnkLightViewport_l1e5284 viewport;  // 0x54
    UnkIdentityMatrix_l1e5284 matrix;   // 0x6c
    void* field_0xb0 = nullptr;
    u8 pad_0xb8[8];
    void* field_0xc0 = nullptr;
    bool field_0xc8 = false;

    UnkLightPass_l1e5284() { vtable = &g_unk_7101a1eae8[2]; }
};

struct UnkVectorLightPass_l1e5284 : UnkLightPass_l1e5284 {
    void* field_0xd0 = nullptr;
    base::global::CRntVector<void*> items0{8};  // 0xd8
    base::global::CRntVector<void*> items1{8};  // 0x100
};
static_assert(__builtin_offsetof(UnkVectorLightPass_l1e5284, matrix) == 0x6c, "layout");
static_assert(__builtin_offsetof(UnkVectorLightPass_l1e5284, field_0xb0) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkVectorLightPass_l1e5284, items1) == 0x100, "layout");

void fn_71001e5284(UnkVectorLightPass_l1e5284* self) {
    new (self) UnkVectorLightPass_l1e5284;
}
