#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A node of a singly linked list of string ids.
struct UnkStrIdNode {
    base::global::CStrId id;
    UnkStrIdNode* next;
};
