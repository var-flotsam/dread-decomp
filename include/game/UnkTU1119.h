#pragma once

// UnkTU1119: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1119,
// 0x71006ff6ec-0x710070104c), and the layout its own files share. One declaration per symbol: include this
// instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkTU1119Object;
void fn_71006ff6ec(UnkTU1119Object* self, u32 id);

template <class T>
struct UnkOpt_l6ff9c4 {
    T value;
    bool has;
};

struct UnkFollowed_l6ff9c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();  // whether it is active
};

struct UnkPair_l6ff9c4 {
    u64 field_0x0;
    u64 field_0x8;
};

// Default steering values, used where the override is not set.
struct UnkSteerDefaults_l7003b4 {
    u8 pad_0x0[0x58];
    u32 mode;      // 0x58
    f32 range;     // 0x5c
    f32 strength;  // 0x60
};

// A point, copied component by component.
struct UnkSteerPoint_l7003b4 {
    f32 x;
    f32 y;

    UnkSteerPoint_l7003b4(const UnkSteerPoint_l7003b4& o) : x(o.x), y(o.y) {}
    UnkSteerPoint_l7003b4& operator=(const UnkSteerPoint_l7003b4& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// Values that override the object's own (each with whether it is set).
struct UnkOverrides_l6ff9c4 {
    UnkOpt_l6ff9c4<base::math::CVector3D> field_0x0;
    UnkOpt_l6ff9c4<u32> field_0x10;
    UnkOpt_l6ff9c4<UnkPair_l6ff9c4> field_0x18;
    UnkOpt_l6ff9c4<UnkFollowed_l6ff9c4*> followed;  // 0x30
    u8 pad_0x40[0x5c - 0x40];
    UnkOpt_l6ff9c4<u32> steer_mode;      // 0x5c
    UnkOpt_l6ff9c4<f32> steer_range;     // 0x64
    UnkOpt_l6ff9c4<f32> steer_strength;  // 0x6c
    u8 pad_0x74[0x10f - 0x74];
    UnkOpt_l6ff9c4<u8> field_0x10f;
    u8 pad_0x111[0x15c - 0x111];
    UnkOpt_l6ff9c4<f32> near_distance;  // 0x15c
    u8 pad_0x164[0x170 - 0x164];
    u64 field_0x170;
};
static_assert(__builtin_offsetof(UnkOverrides_l6ff9c4, field_0x10f) == 0x10f, "layout");
static_assert(__builtin_offsetof(UnkOverrides_l6ff9c4, field_0x170) == 0x170, "layout");

struct UnkTU1119_l6ff9c4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;               // 0x30
    base::math::CVector3D target;  // 0x38
    base::math::CVector3D field_0x44;
    u32 field_0x50;
    u8 pad_0x54[4];
    UnkPair_l6ff9c4 field_0x58;
    UnkSteerDefaults_l7003b4* steer_defaults;  // 0x68
    u8 pad_0x70[0xac - 0x70];
    s32 field_0xac;
    u8 pad_0xb0[0xc4 - 0xb0];
    f32 height;  // 0xc4
    bool field_0xc8;
    u8 pad_0xc9[0xd4 - 0xc9];
    UnkSteerPoint_l7003b4 field_0xd4;
    UnkSteerPoint_l7003b4 field_0xdc;
    base::math::CVector2D field_0xe4;
    u8 pad_0xec[0xf8 - 0xec];
    u32 field_0xf8;
    u8 pad_0xfc[0x210 - 0xfc];
    bool field_0x210;
    u8 pad_0x211[0x12cb0 - 0x211];
    UnkOverrides_l6ff9c4 overrides;  // 0x12cb0
    u8 pad_0x12e28[8];
    UnkSteerPoint_l7003b4 steer_point;  // 0x12e30
};
static_assert(__builtin_offsetof(UnkTU1119_l6ff9c4, field_0x210) == 0x210, "layout");
static_assert(__builtin_offsetof(UnkTU1119_l6ff9c4, overrides) == 0x12cb0, "layout");
static_assert(__builtin_offsetof(UnkTU1119_l6ff9c4, steer_point) == 0x12e30, "layout");

// Picks the point to steer at and sets the direction toward it (UnkTU1119_Steer_l7003b4.cpp).
void fn_71007003b4(UnkTU1119_l6ff9c4* self, base::math::CVector2D* pos);
extern void* g_unk_7101a6ba70[];  // a vtable
