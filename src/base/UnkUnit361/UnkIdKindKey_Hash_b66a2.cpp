// Unit 361 of tools/tu_map.py (base/UnkIdKindKey.h): the hash of an id and kind pair, the kind in bits
// 16-23 above the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

u32 PackIdAndKindIntoHashKey(u16 a, u8 b) {
    return (static_cast<u32>(b) << 16) | a;
}
