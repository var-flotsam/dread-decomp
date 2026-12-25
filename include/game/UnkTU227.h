#pragma once

// UnkTU227: functions of this translation unit that other files call (tools/tu_map.py unit 227,
// 0x710019ea5c-0x710019fe7c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSphereSource;
// The source's centre and radius (the radius stays -1 when it has none).
void fn_710019fc40(UnkSphereSource* self, base::math::Vector3* center, f32* radius);

// The unit's light: its values and the curves that animate them.

// A key of a curve: its time, value and tangents.
struct UnkLightKey {
    f32 time;
    f32 in_tangent;
    f32 out_tangent;
    f32 value;
};

// The keys of one curve in the light's description.
struct UnkLightKeys {
    u32 count;
    u32 field_0x4;
    u32 field_0x8;
    f32 field_0xc;
    f32 default_value;
    UnkLightKey* keys;  // 0x18
};

// One component's curve: a Hermite spline through sorted keys, its default value when it has none.
struct UnkLightChannel {
    u32 count = 0;
    u32 field_0x4 = 0x7fffffff;
    f32 field_0x8 = 0.0f;
    f32 default_value = 0.0f;
    UnkLightKey* keys = nullptr;

    void SetKeys(const UnkLightKeys& source) {
        count = source.count;
        field_0x4 = source.field_0x8;
        field_0x8 = source.field_0xc;
        default_value = source.default_value;
        keys = source.keys;
    }
};

// Curves with their value at the last time they were sampled.
struct UnkLightCurve1 {
    f32 value = 0.0f;
    UnkLightChannel channel;  // 0x8
};
static_assert(sizeof(UnkLightCurve1) == 0x20, "UnkLightCurve1 layout");

struct UnkLightCurve3 {
    base::math::Vector3 value{0.0f, 0.0f, 0.0f};
    UnkLightChannel x;  // 0x10
    UnkLightChannel y;  // 0x28
    UnkLightChannel z;  // 0x40
};
static_assert(sizeof(UnkLightCurve3) == 0x58, "UnkLightCurve3 layout");

struct UnkLightCurve4 {
    base::math::CVector4D value{0.0f, 0.0f, 0.0f, 0.0f};
    UnkLightChannel x;  // 0x10
    UnkLightChannel y;  // 0x28
    UnkLightChannel z;  // 0x40
    UnkLightChannel w;  // 0x58
};
static_assert(sizeof(UnkLightCurve4) == 0x70, "UnkLightCurve4 layout");

enum UnkLightEnd : s32 {
    UnkLightEnd_Hold = 0,
    UnkLightEnd_Loop = 1,
};

struct UnkAnimatedLight {
    u8 pad_0x0[0x20];
    u32 field_0x20;
    base::math::Vector3 position;        // 0x24
    base::math::Vector3 direction;       // 0x30
    base::math::CVector4D color0;        // 0x3c
    base::math::CVector4D color1;        // 0x4c
    base::math::CVector4D color2;        // 0x5c
    base::math::CVector4D color3;        // 0x6c
    f32 near_distance;                   // 0x7c
    f32 far_distance;                    // 0x80
    f32 inner_angle;                     // 0x84
    f32 outer_angle;                     // 0x88
    u8 pad_0x8c[0x8];
    u32 field_0x94;
    s32 end_mode;                        // 0x98 (UnkLightEnd)
    f32 length;                          // 0x9c
    UnkLightCurve1* near_curve;          // 0xa0
    UnkLightCurve1* far_curve;           // 0xa8
    UnkLightCurve3* position_curve;      // 0xb0
    UnkLightCurve4* color0_curve;        // 0xb8
    UnkLightCurve4* color1_curve;        // 0xc0
    UnkLightCurve4* color2_curve;        // 0xc8
    UnkLightCurve4* color3_curve;        // 0xd0
    UnkLightCurve3* direction_curve;     // 0xd8
    f32 time;                            // 0xe0
    u8 pad_0xe4[0xc];
    u64 field_0xf0;
    u8 pad_0xf8[0x4];
    base::math::CVector4D field_0xfc;
    u8 pad_0x10c[0xae];
    bool field_0x1ba;
};
static_assert(__builtin_offsetof(UnkAnimatedLight, field_0x94) == 0x94, "UnkAnimatedLight layout");
static_assert(__builtin_offsetof(UnkAnimatedLight, time) == 0xe0, "UnkAnimatedLight layout");
static_assert(__builtin_offsetof(UnkAnimatedLight, field_0x1ba) == 0x1ba, "UnkAnimatedLight layout");

// Moves the light to `time` on its curves.
void fn_710019f4c4(UnkAnimatedLight* self, f32 time);
