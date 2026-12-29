#pragma once

// The members of the reflected CBigFistAttack, whose generated class only has padding there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CAttack.h"
#include "types.h"

struct UnkRecord_3e16b4 : CAttack {
    ~UnkRecord_3e16b4() override;
    __attribute__((always_inline)) UnkRecord_3e16b4& operator=(const UnkRecord_3e16b4& other) = default;
    u64 field_0x28;
    s32 state;      // 0x30
    f32 loop_time;  // 0x34
    UnkAnimationListener field_0x38;
    bool field_0x58;
};
static_assert(sizeof(UnkRecord_3e16b4) == 0x60, "UnkRecord_3e16b4 size");
