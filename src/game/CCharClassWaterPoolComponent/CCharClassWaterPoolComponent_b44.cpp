// A constructor in the CCharClassWaterPoolComponent unit (tools/tu_map.py unit 1396): the 0x40-byte
// object fn_71004076e4 builds at +0x14750 (its base vtable, an empty array with capacity 10, flags
// 0xf and the default allocator, then its own vtable g_unk_7101a33fa0), followed by a cleared word
// and -1 at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkWaterPool.h"
#include "types.h"

struct UnkWaterPoolList_b44a2;  // The name in fn_710090bf18's symbol.

void fn_710090bf18(UnkWaterPoolList_b44a2* self) { new (self) UnkWaterLevelEntry(); }
