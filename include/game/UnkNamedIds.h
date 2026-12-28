#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdVector.h"

struct UnkNamedIds {
    UnkStrIdTwoStep name;
    UnkIdVector ids;

    __attribute__((always_inline)) ~UnkNamedIds() {}
};
void fn_71009ba4ac(UnkNamedIds* self);
