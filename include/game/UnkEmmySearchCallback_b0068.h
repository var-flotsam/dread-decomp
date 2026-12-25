#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEmmySearchingAction_b0068;

// A callback bound to the action: the object and the function called with it.
struct UnkEmmySearchCallback_b0068 {
    UnkEmmySearchingAction_b0068* self;
    void (*fn)(UnkEmmySearchingAction_b0068*);
};
