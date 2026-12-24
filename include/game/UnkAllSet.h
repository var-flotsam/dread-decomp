#pragma once

// Whether three pointers are all set, every one read before the test: how the abilities check that the player
// has its components (fn_710030c340, fn_71003096fc).
// Inferred names, layouts and comments are unchecked unless marked.

static inline bool AllSet(const void* a, const void* b, const void* c) {
    return a && b && c;
}
