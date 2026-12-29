#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

class UnkAnimationComponent;

struct UnkEmmyOwner2_b62a3 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkEmmyAI_l554f18 {
    u8 pad_0x0[0x30];
    UnkEmmyOwner2_b62a3* owner;  // 0x30
    u8 pad_0x38[0x149b0 - 0x38];
    // The tunable values.
    f32 field_0x149b0;
    u8 pad_0x149b4[0x14a20 - 0x149b4];
    f32 field_0x14a20;
    u8 pad_0x14a24[0x14a90 - 0x14a24];
    f32 field_0x14a90;
    u8 pad_0x14a94[0x14b00 - 0x14a94];
    f32 field_0x14b00;
    u8 pad_0x14b04[0x14c14 - 0x14b04];
    bool field_0x14c14;
    u8 pad_0x14c15[0x29350 - 0x14c15];
    u8 field_0x29350[1];
    u8 pad_0x29351[0x2a300 - 0x29351];
    u8 cellKeys[0x5c];  // 0x2a300, the table of cell sides
    u32 keyCount;       // 0x2a35c, the table's node count
    u8 pad_0x2a360[0x2a5a8 - 0x2a360];
    base::UnkCountedArray<base::global::CStrId, 8> names;  // 0x2a5a8, a fixed list of string ids
    base::math::CVector2D first;   // 0x2a5ec
    base::math::CVector2D second;  // 0x2a5f4
};
static_assert(__builtin_offsetof(UnkEmmyAI_l554f18, field_0x29350) == 0x29350, "UnkEmmyAI_l554f18 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l554f18, first) == 0x2a5ec, "UnkEmmyAI_l554f18 layout");

struct UnkEmmyAI2_b62a3 : UnkEmmyAI_l554f18 {};
