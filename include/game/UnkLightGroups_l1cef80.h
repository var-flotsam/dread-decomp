#pragma once

// The graphics system's lights (unit 259) in their sixteen groups by kind and shadowing: the entries, how many each
// group has, and the data that each light's shader reads.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkSphere.h"
#include "types.h"

static inline f32 ToRadians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

struct UnkLight_l1d54e0 {
    u8 pad_0x0[0x20];
    u32 kind;               // 0x20
    base::math::Vector3 position;   // 0x24
    base::math::Vector3 direction;  // 0x30
    base::math::Vector3 color;      // 0x3c
    u8 pad_0x48[0x7c - 0x48];
    f32 range_near;         // 0x7c
    f32 range_far;          // 0x80
    f32 angle_inner;        // 0x84
    f32 angle_outer;        // 0x88
    u8 pad_0x8c[0xe8 - 0x8c];
    f32 intensity;          // 0xe8
    f32 intensity_scale;    // 0xec
    f32 field_0xf0;
    f32 field_0xf4;
    u8 field_0xf8;
    f32 field_0xfc[4];
    f32 field_0x10c;
    f32 field_0x110;
    f32 field_0x114;
    f32 field_0x118;
    u8 pad_0x11c[4];
    u32 field_0x120;
    u32 field_0x124;
    u8 pad_0x128[0x130 - 0x128];
    void* shadow_map;       // 0x130
    base::math::Matrix44 shadow_matrix;  // 0x138
    u8 pad_0x178[0x1ba - 0x178];
    u8 field_0x1ba;
    u8 field_0x1bb;
    u8 field_0x1bc;
    u8 field_0x1bd;
    u8 field_0x1be;

    // The far end of the range and the outer angle, each kept above the other.
    f32 Range() const { return range_near < range_far ? range_far : range_near + 0.001f; }
    f32 Angle() const { return angle_inner < angle_outer ? angle_outer : angle_inner + 0.001f; }
    // The radius of a cone light's rim, at the far end of its range.
    f32 RimRadius() const { return Range() * tanf(ToRadians(Angle()) * 0.5f); }
};
static_assert(__builtin_offsetof(UnkLight_l1d54e0, shadow_matrix) == 0x138, "layout");
static_assert(__builtin_offsetof(UnkLight_l1d54e0, field_0x1be) == 0x1be, "layout");

struct UnkLightEntry_l1d54e0 {
    u8 pad_0x0[0x20];
    UnkSphere sphere;  // 0x20
    u8 pad_0x70[0x8];
    UnkLight_l1d54e0* light;  // 0x78
    u8 pad_0x80[0xd8 - 0x80];
    void* projected_texture;  // 0xd8
};
static_assert(__builtin_offsetof(UnkLightEntry_l1d54e0, light) == 0x78, "layout");

// One light's shader data: eight rows of four floats.
struct UnkLightData_l1cef80 {
    f32 kind;                // 0x0
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 range_near;          // 0x10
    f32 range_far;           // 0x14
    f32 cone_inner;          // 0x18: half-angles, in radians
    f32 cone_outer;          // 0x1c
    base::math::Vector3 color;           // 0x20
    f32 field_0x2c;
    base::math::Vector3 start;           // 0x30
    f32 start_w;             // 0x3c
    base::math::Vector3 end;             // 0x40
    f32 end_w;               // 0x4c
    f32 shadow_bias;         // 0x50
    f32 shadow_texel_x;      // 0x54
    f32 shadow_texel_y;      // 0x58
    f32 shadow_strength;     // 0x5c
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70[4];
};
static_assert(sizeof(UnkLightData_l1cef80) == 0x80, "layout");

extern u32 g_unk_716e5548d0[16];
extern UnkLightEntry_l1d54e0* g_unk_716e586940[16][100] __attribute__((visibility("hidden")));
extern UnkLightData_l1cef80 g_unk_716e55493c[16][100] __attribute__((visibility("hidden")));
