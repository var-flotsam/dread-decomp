// Unit 2200: the move helper of the iterator value over a reflected array of 0x40-byte elements (ids and
// words, moved out of the source).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCollectionIter.h"
#include "game/UnkTU2200Elem_lc91f48.h"
#include "types.h"

void fn_7100c91878(void* dst, const void* src) {
    using Pair = base::UnkIterValue<UnkTU2200Elem_lc91f48>;
    new (dst) Pair(static_cast<Pair&&>(*static_cast<Pair*>(const_cast<void*>(src))));
}
