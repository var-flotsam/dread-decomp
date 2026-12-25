#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "game/UnkBoundObject_b260.h"
#include "types.h"

// The bound objects by id, and a word after them.
struct UnkIdMap_b260 : base::global::CRntDictionary<base::global::CStrId, UnkBoundObject_b260*> {
    u64 field_0x48;
};
