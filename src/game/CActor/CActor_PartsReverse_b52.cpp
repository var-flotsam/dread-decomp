// Copies of fn_71002325f8 (src/game/CActor/CActor_PartsReverse_b51.cpp) in the CActor unit: each
// calls one virtual of every object in the actor's map at +0xa0, last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_71002325f8.h"
#include "types.h"

struct UnkActorParts_b52;

void fn_71002326d0(void* object) {
    auto* self = static_cast<UnkObject_71002325f8*>(object);
    for (s32 i = self->count - 1; i >= 0; --i)
        self->field_0xa0[static_cast<u32>(i)]->vf_0x88();
}

void fn_71002328dc(UnkActorParts_b52* object) {
    auto* self = reinterpret_cast<UnkObject_71002325f8*>(object);
    for (s32 i = self->count - 1; i >= 0; --i)
        self->field_0xa0[static_cast<u32>(i)]->vf_0x48();
}
