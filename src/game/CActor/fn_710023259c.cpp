// A step in the CActor unit (unit 341 of tools/tu_map.py): calls the virtual at 0x90 of each object
// in the actor's map at +0xa0 (its values, as src/game/CActor/fn_71002329e8.cpp walks them), with
// the global flag g_unk_717269c4d8 set for the duration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActorComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkActor_710023259c {
    u8 pad_0x0[0xa0];
    UnkActorComponent** parts;  // 0xa0
    void* ids;                  // 0xa8
    u32 part_count;             // 0xb0
};

void fn_710023259c(UnkActor_710023259c* self) {
    g_unk_717269c4d8 = true;
    for (UnkActorComponent **it = self->parts, **end = it + self->part_count; it != end; ++it)
        (*it)->vf_0x90();
    g_unk_717269c4d8 = false;
}
