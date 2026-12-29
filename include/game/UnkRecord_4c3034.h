#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "types.h"

struct UnkRecord_4c3034 : UnkCooldownXBossAttackData {
    ~UnkRecord_4c3034() override;
    UnkRecord_4c3034& operator=(const UnkRecord_4c3034& other) asm("_Z13fn_71004c3034P16UnkRecord_4c3034PKS_");
    u64 field_0x68;
    f32 field_0x70;
    bool field_0x74;
    UnkAnimationListener field_0x78;
};
