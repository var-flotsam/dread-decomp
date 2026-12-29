#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "types.h"

struct UnkRecord_4ca1a0 : UnkCooldownXBossAttackData {
    ~UnkRecord_4ca1a0() override;
    UnkRecord_4ca1a0& operator=(const UnkRecord_4ca1a0& other) asm("_Z13fn_71004ca1a0P16UnkRecord_4ca1a0PKS_");
    u64 field_0x68;
    UnkAnimationListener field_0x70;
};
static_assert(sizeof(UnkRecord_4ca1a0) == 0x90, "UnkRecord_4ca1a0 layout");
