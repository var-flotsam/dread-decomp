// Unit 2200 (CCutSceneDef neighbourhood): fn_7100c8e8e4 is the move constructor, type-erased, of the pair an iterator
// over an array of 0xa0-byte entries yields (base::refl_IterValueMove's code); the entries only have a copy constructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCollectionIter.h"
#include "types.h"

struct UnkElemA0_lc8e8e4 {
    u64 words[20];
    UnkElemA0_lc8e8e4(const UnkElemA0_lc8e8e4& other);  // fn_7100c8bba4
};

void fn_7100c8e8e4(void* dst, const void* src) {
    using Pair = base::UnkIterValue<UnkElemA0_lc8e8e4>;
    new (dst) Pair(static_cast<Pair&&>(*static_cast<Pair*>(const_cast<void*>(src))));
}
