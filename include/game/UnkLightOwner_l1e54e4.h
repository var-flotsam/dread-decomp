#pragma once

// The owner of the shadowmap vector light pass (unit 264): its light, its camera and the pass's matrix and
// target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkCamera_l1e5794;
struct UnkLight_l1e5794;
struct UnkRenderTargetA1;

struct UnkLightOwner_l1e54e4 {
    u8 pad_0x0[8];
    u8 field_0x8;  // 0x8
    u8 field_0x9;  // 0x9
    const UnkLight_l1e5794* light;  // 0x10
    u8 pad_0x18[0x3c];
    u32 viewport_0x54[6];  // 0x54
    base::math::Matrix44 matrix;  // 0x6c
    u8 pad_0xac[4];
    void* field_0xb0;  // 0xb0
    f32 near_dist;  // 0xb8
    f32 far_dist;   // 0xbc
    u8 pad_0xc0[0x10];
    UnkCamera_l1e5794* camera;  // 0xd0
    void* field_0xd8;  // 0xd8
    u32 field_0xe0;  // 0xe0
    u8 pad_0xe4[0x1c];
    void* field_0x100;  // 0x100
    u32 field_0x108;  // 0x108
    u8 pad_0x10c[0x1c];
    UnkRenderTargetA1* target;  // 0x128
};
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, light) == 0x10, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, field_0xb0) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, camera) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, target) == 0x128, "layout");

// Aims the pass's camera at what the light has to cover; true.
bool fn_71001e5794(UnkLightOwner_l1e54e4* self, void* data);
