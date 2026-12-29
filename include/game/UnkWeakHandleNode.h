#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// A list node: the weak handle of an object and the next node.
struct UnkWeakHandleNode {
    WeakHandle* handle;
    UnkWeakHandleNode* next;
};
