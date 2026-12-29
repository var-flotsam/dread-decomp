// Unit 2566 (tools/tu_map.py; hint CMinimapManager::CTunableMinimapManager): the move helper (CType+0x38) of
// the iterator value over the keyed array of 0x118-byte records by u32 key. A record's move: a word, three
// string ids taken over, plain words and blocks, a string moved (fn_710007eab4) and a string with 0x20 bytes
// of storage copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCollectionIter.h"
#include "game/UnkKeyed118Value.h"

void fn_7100ead260(void* dst, const void* src) {
    base::refl_IterValueMove<UnkKeyed118Value>(dst, src);
}
