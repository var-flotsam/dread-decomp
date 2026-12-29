#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "reflected/CAttack.h"
#include "types.h"

struct UnkChozoWarriorAttackFields : CAttack {
    ~UnkChozoWarriorAttackFields() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};
static_assert(sizeof(UnkChozoWarriorAttackFields) == 0x40, "UnkChozoWarriorAttackFields size");
