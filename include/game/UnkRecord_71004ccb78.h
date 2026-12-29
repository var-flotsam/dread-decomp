#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCooldownXBossAttackData.h"
#include "game/UnkPair.h"
#include "types.h"

struct UnkRecord_71004ccb78 : UnkCooldownXBossAttackData {
    ~UnkRecord_71004ccb78() override;
    UnkPair field_0x68;
    u64 field_0x78;
    u64 field_0x80;
    u64 field_0x88;
    u32 field_0x90;
};
static_assert(__builtin_offsetof(UnkRecord_71004ccb78, field_0x90) == 0x90, "UnkRecord_71004ccb78 layout");
