// A step in the CActor unit (unit 341 of tools/tu_map.py): calls the virtual at 0x80 of each object
// in the actor's map at +0xa0 (as src/game/CActor/fn_710023259c.cpp walks them), last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_71002325f8.h"
#include "types.h"

struct UnkActor_71002325f8;

void fn_71002325f8(UnkActor_71002325f8* actor) {
    auto* self = reinterpret_cast<UnkObject_71002325f8*>(actor);
    for (s32 i = self->count - 1; i >= 0; --i)
        self->field_0xa0[static_cast<u32>(i)]->vf_0x80();
}
