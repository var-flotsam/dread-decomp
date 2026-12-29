#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

struct UnkFXIdNode {
    base::global::CStrId id;
    UnkFXIdNode* next;
    UnkFXIdNode* prev;
};
