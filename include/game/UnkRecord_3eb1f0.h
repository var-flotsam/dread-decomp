#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CAttack.h"
#include "types.h"

struct UnkRecord_3eb1f0 : CAttack {
    ~UnkRecord_3eb1f0() override;
    __attribute__((always_inline)) UnkRecord_3eb1f0& operator=(const UnkRecord_3eb1f0& other) = default;
    void* field_0x28;
    u32 field_0x30;
    s32 field_0x34;
    UnkAnimationListener field_0x38;
    f32 field_0x58;
    u32 field_0x5c;
};
static_assert(sizeof(UnkRecord_3eb1f0) == 0x60, "UnkRecord_3eb1f0 layout");
