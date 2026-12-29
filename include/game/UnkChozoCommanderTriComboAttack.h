#pragma once

// The members of the reflected CChozoCommanderTriComboAttack, whose generated class only has padding there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "types.h"

struct UnkChozoCommanderTriComboAttack : CChozoCommanderGroundAttack {
    ~UnkChozoCommanderTriComboAttack() override;
    UnkChozoCommanderTriComboAttack& operator=(const UnkChozoCommanderTriComboAttack& other) asm("_Z13fn_710043ccacP16UnkRecord_43ccacPKS_");
    u64 field_0x50;
    f32 field_0x58;
    f32 field_0x5c;
    UnkAnimationListener field_0x60;
};
static_assert(sizeof(UnkChozoCommanderTriComboAttack) == 0x80, "UnkChozoCommanderTriComboAttack size");
