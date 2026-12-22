#pragma once

// A view of CSamusMovement, as far as its unit reads it. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkActor;
struct UnkLegNode;

// The current mode (+0x2d08): its kind at +0x10 (0xf when there is none).
struct UnkSamusMode {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkSamusMovement {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0xf0];
    WeakHandle* field_0x128;  // a target
    u8 pad_0x130[0x24];
    f32 field_0x154[3];  // a direction
    u8 pad_0x160[0x248];
    bool field_0x3a8;
    u8 pad_0x3a9[0x295f];
    UnkSamusMode* mode;
    u8 pad_0x2d10[0x448];
    f32 field_0x3158;
    u8 pad_0x315c[0x40c];
    f32 field_0x3568;
    u8 pad_0x356c[0x1cf4];
    u8 timer[0xb0];  // +0x5260 (fn_710002fa90 restarts it, fn_710002fb70 tests it)
    u32 field_0x5310;
    u8 pad_0x5314[0x10];
    f32 field_0x5324;  // a value, and the target it approaches
    f32 field_0x5328;
    base::math::Vector3 field_0x532c;  // the two leg positions (reset to g_unk_710164779c)
    base::math::Vector3 field_0x5338;
    u8 pad_0x5344[0x124];
    UnkLegNode* legs[2];
};
static_assert(__builtin_offsetof(UnkSamusMovement, mode) == 0x2d08, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x3158) == 0x3158, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x3568) == 0x3568, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, timer) == 0x5260, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x532c) == 0x532c, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, legs) == 0x5468, "UnkSamusMovement placeholder layout");
