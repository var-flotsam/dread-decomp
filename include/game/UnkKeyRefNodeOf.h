#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A list node of a key and a counted reference (the video manager's lists).
template <class Ref>
struct UnkKeyRefNodeOf {
    u32 key;
    Ref ref;
    UnkKeyRefNodeOf* next;
};
