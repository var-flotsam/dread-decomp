// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkPlainVector.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// Equality of two such iterator values: the keys by identity, then the objects' words at 0x10
// (zero for no object).
struct UnkRefObjectId : UnkRefObject {
    u64 field_0x10;
};
