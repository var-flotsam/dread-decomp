// Unit 2565 (tools/tu_map.py): the destructor of a secondary base (vtable g_unk_7101aa9d38 at +0x18)
// that holds a string id at +0 and calls no base destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkTU2563.h"
#include "game/UnkUnit2565Value_A6_b74.h"

void fn_7100e7c4fc(char* self) {
    reinterpret_cast<UnkUnit2565Value_A6_b74*>(self)->base.vtable = reinterpret_cast<char*>(g_unk_7101aa9d38) + 0x10;
    base::UnkStrIdAt<0>::Release(self);
}
