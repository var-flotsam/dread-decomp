// Unit 1161 (tools/tu_map.py, no name hint). fn_7100745b74: the deleting destructor beside fn_7100745b24
// (src/game/UnkUnit1161/UnkUnit1161_b42.cpp): the vtable, then the member at +0xe8 (fn_7100745804
// destroys it) and the array of pointers at +0xb8 (freed when it holds one), then the object is freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkHolder_1161_b43a2.h"
#include "game/UnkTU1160.h"
#include "game/UnkTU1161.h"
#include "types.h"


void fn_7100745b74(UnkHolder_1161_b43a2* self) {
    self->vtable = &g_unk_7101a6da30[2];
    fn_7100745804(self->member());
    self->items.Free();
    delete reinterpret_cast<char*>(self);
}
