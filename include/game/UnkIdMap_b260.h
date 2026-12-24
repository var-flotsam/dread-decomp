// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/global/CRntDictionary.h"
#include "game/UnkBoundObject_b260.h"
#include "types.h"

// The bound objects by id, and a word after them.
struct UnkIdMap_b260 : base::global::CRntDictionary<base::global::CStrId, UnkBoundObject_b260*> {
    u64 field_0x48;
};
