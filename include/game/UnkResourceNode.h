#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "game/UnkResourceKey.h"

struct UnkResourceNode {
    UnkKeyObject* key;
    base::core::CAsset* value;
    UnkResourceNode* next;
};
