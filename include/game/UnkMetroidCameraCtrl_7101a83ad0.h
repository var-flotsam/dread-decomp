#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>

#include "game/CMetroidCameraCtrl.h"
#include "game/UnkObject_7100763ed4.h"
#include "game/UnkTU39.h"
#include "types.h"

// The 0xb0 bytes fn_710002f4e4 builds, a base::NamedHolds (base/NamedHolds.h).
struct UnkBlock_710002f4e4 {
    u64 unk_0x0[0xb0 / 8];
    UnkBlock_710002f4e4() { fn_710002f4e4(this); }
};

// CMetroidCameraCtrl (0x3c8 bytes, vtable g_unk_7101a83ad0), as fn_7100934724 and fn_7100935f60 build it.
struct UnkMetroidCameraCtrl_7101a83ad0 : UnkObject_7100763ed4 {
    u64 field_0x2a0;
    u64 field_0x2a8 = 0;
    u64 field_0x2b0 = 0;
    u64 field_0x2b8 = 0;
    u64 field_0x2c0 = 0;
    u64 field_0x2c8 = 0;
    f32 field_0x2d0 = -FLT_MAX;
    f32 field_0x2d4 = FLT_MAX;
    f32 field_0x2d8 = -FLT_MAX;
    f32 field_0x2dc = FLT_MAX;
    f32 field_0x2e0 = 280.0f;
    f32 field_0x2e4 = 3.0f;
    f32 field_0x2e8 = 3.0f;
    f32 field_0x2ec = 20.0f;
    f32 field_0x2f0 = 20.0f;
    f32 field_0x2f4 = 1.0f;
    f32 field_0x2f8 = 1.0f;
    bool field_0x2fc = false;
    bool field_0x2fd = false;
    u64 field_0x300 = 0;
    u32 field_0x308 = 0;
    UnkBlock_710002f4e4 field_0x310;
    f32 field_0x3c0 = -1.0f;
    f32 field_0x3c4 = 0.0f;

    UnkMetroidCameraCtrl_7101a83ad0();
};

// The vtable is stored before the members are set (the comma in the first initialiser).
inline UnkMetroidCameraCtrl_7101a83ad0::UnkMetroidCameraCtrl_7101a83ad0()
    : field_0x2a0((vtable = g_unk_7101a83ad0 + 0x10, 0)) {}
static_assert(sizeof(UnkMetroidCameraCtrl_7101a83ad0) == 0x3c8, "UnkMetroidCameraCtrl_7101a83ad0 layout");
