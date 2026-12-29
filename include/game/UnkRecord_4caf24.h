#pragma once

// The members of the reflected CCooldownXBossStrongWhipAttack, whose generated class only has padding there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "types.h"

struct UnkRecord_4caf24 : UnkCooldownXBossAttackData {
    ~UnkRecord_4caf24() override;
    __attribute__((always_inline)) UnkRecord_4caf24& operator=(const UnkRecord_4caf24& other) = default;
    u64 field_0x68;
    u32 field_0x70;
    UnkAnimationListener field_0x78;
};
