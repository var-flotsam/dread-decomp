// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/reflection/UnkReflValue.h"
#include "types.h"

// An id built from a string out of line, released like base::global::CStrId.
struct UnkBuiltId {
    union {
        base::global::CStrId id;
    };

    explicit UnkBuiltId(const base::global::CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkBuiltId() { id.~CStrId(); }
};
