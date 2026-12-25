#pragma once

// Whether three pointers are all set, every one read before the test: how the abilities check that the player
// has its components (fn_710030c340, fn_71003096fc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

static inline bool AllSet(const void* a, const void* b, const void* c) {
    return a && b && c;
}
