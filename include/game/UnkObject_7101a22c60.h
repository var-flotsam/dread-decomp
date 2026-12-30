#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// An object with vtable g_unk_7101a22c60 that the shape test (fn_7100d51368) is given. Another view of
// UnkScenarioContact_l7e3db8 (game/UnkScenarioContact_l7e3db8.h), its floats at +0xc seen as a vector.
struct UnkObject_7101a22c60 {
    void** vtable;
    s32 field_0x8;
    base::math::CVector3D field_0xc;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkObject_7101a22c60()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), field_0xc{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};
