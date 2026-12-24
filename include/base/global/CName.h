// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// base::global::CName: a name kept as its 64-bit hash (fn_7100001570, the hash of `length`
// bytes). The name comes from reflection (fn_710000fd7c describes it); reflected default
// values build one from a literal.

#include "base/global/CStrId.h"
#include "types.h"

namespace base::global {

// Tag for a CName built from an already-computed hash (reflected default values store the hash
// directly). The name is ours, not the game's: the original's type, if it has one, is unknown.
struct PrecomputedHash {};

struct CName {
    u64 hash;

    explicit CName(const char* str) : hash(StringCrc64(str, __builtin_strlen(str))) {}
    CName(PrecomputedHash, u64 h) : hash(h) {}
};
static_assert(sizeof(CName) == 0x8, "CName layout");

}  // namespace base::global
