#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A node of a list of pointers: the pointer and the next node.
struct UnkPtrListNode {
    void* value;
    UnkPtrListNode* next;
};
