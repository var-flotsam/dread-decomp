// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

struct UnkEmmySearchingAction_b0068;

// A callback bound to the action: the object and the function called with it.
struct UnkEmmySearchCallback_b0068 {
    UnkEmmySearchingAction_b0068* self;
    void (*fn)(UnkEmmySearchingAction_b0068*);
};
