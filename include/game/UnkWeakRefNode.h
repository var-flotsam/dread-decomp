#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// An entry of a list of targets: a counted reference to a weak handle.
struct UnkWeakRefNode {
    WeakHandle* ref;
    UnkWeakRefNode* next;
};
