#pragma once

// UnkKeySet: one definition for the 3 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "engine/UnkKeyNode.h"
#include "game/UnkRntVector.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkKeySet {
    u8 field_0x0[0x10];
    UnkRntVector<UnkKeyNode*> buckets;  // +0x10
};
