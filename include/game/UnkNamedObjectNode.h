#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNamedObject.h"
#include "types.h"

// A node of the game manager's list of named objects (+0x478).
struct UnkNamedObjectNode {
    UnkNamedObject* value;
    UnkNamedObjectNode* next;
};
