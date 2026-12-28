#pragma once

// A view of CSamusMovement, as far as its unit reads it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    // What fn_71009ef110 keeps between frames: whether a track that picks the feet plays, the slope and
    // the height when it began, and the last two leg positions it was given.
    bool field_0x5344;
    f32 field_0x5348;
    f32 field_0x534c;
    base::math::Vector3 field_0x5350;
    base::math::Vector3 field_0x535c;
    u8 pad_0x5368[0x100];
    UnkLegNode* legs[2];
    // Its settings, a set for field_0x5310 == 1 and one for the other values, each uphill then downhill: the
    // two legs' offsets (the second leg's first), their weights and the height.
    base::math::Vector3 field_0x5478;
    base::math::Vector3 field_0x5484;
    base::math::Vector3 field_0x5490;
    base::math::Vector3 field_0x549c;
    base::math::Vector3 field_0x54a8;
    base::math::Vector3 field_0x54b4;
    base::math::Vector3 field_0x54c0;
    base::math::Vector3 field_0x54cc;
    f32 field_0x54d8;
    f32 field_0x54dc;
    f32 field_0x54e0;
    f32 field_0x54e4;
    f32 field_0x54e8;
    f32 field_0x54ec;
    f32 field_0x54f0;
    f32 field_0x54f4;
    f32 field_0x54f8;
    f32 field_0x54fc;
    f32 field_0x5500;
    f32 field_0x5504;
    // The heights while running at a target, downhill then uphill.
    f32 field_0x5508;
    f32 field_0x550c;
    f32 field_0x5510;
    f32 field_0x5514;
    f32 field_0x5518;
    f32 field_0x551c;
};
static_assert(__builtin_offsetof(UnkSamusMovement, mode) == 0x2d08, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x3158) == 0x3158, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x3568) == 0x3568, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, timer) == 0x5260, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x532c) == 0x532c, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x5350) == 0x5350, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, legs) == 0x5468, "UnkSamusMovement placeholder layout");
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x551c) == 0x551c, "UnkSamusMovement placeholder layout");
