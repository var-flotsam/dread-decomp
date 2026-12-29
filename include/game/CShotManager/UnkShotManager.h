#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAssetLink.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkShotWeakRef.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkListedObj;

struct UnkShot {
    u8 pad_0x0[0x8];
    u32 field_0x8;  // the type (0-4)
    u32 field_0xc;  // the variant (0-1)
    u8 pad_0x10[0x9c];
    base::math::Vector3 field_0xac;
    f32 field_0xb8;  // the direction
    f32 field_0xbc;
    u8 pad_0xc0[0x10];
    base::math::Vector3 field_0xd0;  // the position
    base::math::Vector3 field_0xdc;  // the position last frame
    u8 pad_0xe8[0x62];
    bool field_0x14a;  // live
    u8 pad_0x14b[0x25];
    f32 field_0x170;
    u8 pad_0x174[0x4];
    f32 field_0x178;  // the roll the model is drawn with
    u8 pad_0x17c[0x114];
};
static_assert(sizeof(UnkShot) == 0x290, "UnkShot placeholder layout");

struct UnkShotEffect {
    u8 pad_0x0[0x18];
    bool field_0x18;  // live
    u8 pad_0x19[0xf];
    u32 field_0x28;
    u32 field_0x2c;
    u8 pad_0x30[0xcc];
};
static_assert(sizeof(UnkShotEffect) == 0xfc, "UnkShotEffect placeholder layout");

struct UnkShotModel {
    u8 data[0x8];
};

struct UnkShotManager {
    void** vtable;
    base::global::CRntVector<UnkShot> field_0x8;
    base::global::CRntVector<UnkShotEffect> field_0x30;
    base::global::CRntVector<UnkShot*> field_0x58;  // the live shots first, then null
    u32 field_0x80;                        // how many shots are live
    u8 pad_0x84[0x4];
    UnkShotModel field_0x88[5][2];
    u32 field_0xd8[5][2];  // instances drawn this frame per type and variant
    u64 field_0x100[5][2];
    u64 field_0x150[5][2];
    u64* field_0x1a0[5][2][2];  // the render instances per type and variant, and of their second part
    void* field_0x240[5][5];
    u8 field_0x308[0x3c0];  // the preset names (string ids)
    base::core::CAssetLink field_0x6c8[15][8];  // the resolved presets
    f32 field_0x1208;
    u8 pad_0x120c[0x4];
    base::global::CRntVector<UnkShotWeakRef> field_0x1210;
    base::global::CRntVector<UnkListedObj*> field_0x1238;  // the shot lights
    u32 field_0x1260;
    u8 pad_0x1264[0x4];
    WeakHandle* field_0x1268;  // a counted reference to an object's weak handle
    bool field_0x1270;  // reset everything on the next update
};
static_assert(__builtin_offsetof(UnkShotManager, field_0x240) == 0x240, "UnkShotManager placeholder layout");
static_assert(__builtin_offsetof(UnkShotManager, field_0x6c8) == 0x6c8, "UnkShotManager placeholder layout");
static_assert(__builtin_offsetof(UnkShotManager, field_0x1210) == 0x1210, "UnkShotManager placeholder layout");
static_assert(__builtin_offsetof(UnkShotManager, field_0x1270) == 0x1270, "UnkShotManager placeholder layout");
static_assert(sizeof(UnkShotManager) == 0x1278, "UnkShotManager placeholder layout");
