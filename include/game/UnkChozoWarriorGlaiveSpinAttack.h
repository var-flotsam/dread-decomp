#pragma once

// The members of the reflected CChozoWarriorGlaiveSpinAttack, whose generated class only has padding there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkChozoWarriorAttackFields.h"
#include "types.h"

struct UnkChozoWarriorGlaiveSpinAttack : UnkChozoWarriorAttackFields {
    ~UnkChozoWarriorGlaiveSpinAttack() override;
    u64 field_0x40;
};
static_assert(sizeof(UnkChozoWarriorGlaiveSpinAttack) == 0x48, "UnkChozoWarriorGlaiveSpinAttack size");
