#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLifeChange_ovb0000 {
    f32 life;
    bool increased;
    UnkLifeChange_ovb0000(f32 life_, bool increased_) : life(life_), increased(increased_) {}
};
