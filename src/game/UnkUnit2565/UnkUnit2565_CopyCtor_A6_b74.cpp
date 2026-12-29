// Unit 2565 (tools/tu_map.py): the reflected copy constructor (slot 0x30) of a 0x5f78-byte type: a
// string id, four words, then a secondary base (vtable g_unk_7101aa9d38 at +0x18; its destructor is
// fn_7100e7c4fc) whose plain data is copied as one block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkUnit2565Value_A6_b74.h"

void fn_7100e7c434(void* dst, const void* src) {
    new (dst) UnkUnit2565Value_A6_b74(*static_cast<const UnkUnit2565Value_A6_b74*>(src));
}
