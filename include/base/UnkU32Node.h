#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A node of a singly linked list of 32-bit words.
struct UnkU32Node {
    u32 value;
    UnkU32Node* next;
};
