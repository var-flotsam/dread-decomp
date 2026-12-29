#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

struct UnkRecord_49f0c8 : CAttack {
    ~UnkRecord_49f0c8() override;
    u64 field_0x28;
    u32 field_0x30;
    UnkAnimationListener field_0x38;
    UnkWeakTarget* field_0x58;
    f32 field_0x60;
};
static_assert(sizeof(UnkRecord_49f0c8) == 0x68, "UnkRecord_49f0c8 layout");
