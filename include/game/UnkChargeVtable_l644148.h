#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkChargeAnim_l644148.h"

struct UnkQuetzoaChargeAttack_l644148;

struct UnkChargeVtable_l644148 {
    void* pad_0x0[22];
    UnkChargeAnim_l644148** (*vf_0xb0)(UnkQuetzoaChargeAttack_l644148* self);
};
