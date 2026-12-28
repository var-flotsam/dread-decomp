// CCharClassLavaPoolComponent's unit (tools/tu_map.py; the name from reflection): passes the flag
// to fn_71009025d8 and its inverse to fn_710024fa0c; returns 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponent.h"
#include "types.h"

struct UnkStruct_710024fa0c;
struct UnkLavaPool_b45a2;
bool fn_71009025d8(UnkLavaPool_b45a2* self, bool on);

u32 fn_71008fc70c(UnkLavaPool_b45a2* self, bool on) {
    fn_71009025d8(self, on);
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), !on);
    return 0;
}
