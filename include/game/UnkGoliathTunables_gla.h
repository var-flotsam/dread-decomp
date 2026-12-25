#pragma once

// The Goliath attack's tunables, the global g_tunable_char_class_goliath_attack (include/game/CCharClassGoliathAttack.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGoliathTunables_gla {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    f32 field_0x2c;
    f32 distance;
};
