// Moves of cached iterator values with string-id keys and 8-byte elements, as fn_7100251208
// (src/game_s1/fn_71000cd580.cpp): fn_7100d6e344.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

void fn_7100d6e344(void* dst, const void* src) {
    base::refl_IterValueMove<u64, UnkMovedStrId>(dst, src);
}
