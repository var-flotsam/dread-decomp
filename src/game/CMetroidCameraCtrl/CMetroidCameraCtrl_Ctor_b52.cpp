// Unit 1424 of tools/tu_map.py (CMetroidCameraCtrl): a camera controller's constructor,
// fn_7100934724. It runs the shared camera-controller base constructor (fn_7100763ed4), sets
// the vtable, sets its limits (-FLT_MAX/FLT_MAX pairs) and tunables, constructs a member at
// +0x310 (fn_710002f4e4) and sets three base fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>
#include <new>
#include "game/CMetroidCameraCtrl.h"
#include "game/UnkObject_7100763ed4.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkMetroidCameraMember_b52 {
    u64 unk_0x0[0xb0 / 8];
    UnkMetroidCameraMember_b52() { fn_710002f4e4(this); }
};

struct UnkMetroidCameraCtrl_b52 : UnkObject_7100763ed4 {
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
    UnkMetroidCameraMember_b52 field_0x310;
    f32 field_0x3c0 = -1.0f;
    f32 field_0x3c4 = 0.0f;

    UnkMetroidCameraCtrl_b52();
};

// The vtable is stored before the members are set (the comma in the first initialiser).
inline UnkMetroidCameraCtrl_b52::UnkMetroidCameraCtrl_b52()
    : field_0x2a0((vtable = g_unk_7101a83ad0 + 0x10, 0)) {
    field_0x28 = 1;  // the priority
    field_0xa4 = 0;  // the update period
    field_0x9c = 1;  // the update mode
}

void fn_7100934724(UnkMetroidCameraCtrl_b52* self) { new (self) UnkMetroidCameraCtrl_b52; }
