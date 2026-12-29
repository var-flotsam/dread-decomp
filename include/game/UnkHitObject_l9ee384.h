#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"

struct UnkHitOwner_l9ee384;

struct UnkHitObject_l9ee384 : base::RefCounted {
    UnkHitOwner_l9ee384* owner;
};
