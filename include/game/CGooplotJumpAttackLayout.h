#pragma once

// CGooplotJumpAttack's layout, for the 2 sources that each wrote it out (the unit header game/CGooplotJumpAttack.h stays declarations only).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "types.h"

struct CGooplotJumpAttack : CAttack {
    ~CGooplotJumpAttack() override;
    u64 field_0x28;
    u32 field_0x30;
    UnkAttackListener_7101a2aef8 field_0x38;
    u64 field_0x58;
    bool field_0x60;
    UnkAttackWords<6> field_0x64;
    u32 field_0x7c;
    u32 field_0x80;
};
