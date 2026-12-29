#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// An attack with a listener at +0x38, whose weak handle is at +0x50.
struct UnkLinkedAttack : UnkAttackBase {
    u8 pad_0x20[0x18];
    u8 field_0x38[0x18];
    WeakHandle* field_0x50;
};
static_assert(sizeof(UnkLinkedAttack) == 0x58, "UnkLinkedAttack layout");
