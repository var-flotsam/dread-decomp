// CMovementComponent unit: constructs a movement component in place (the constructor fn_71010d0754, inlined:
// component base, vtable, members, the reset values and the virtual at +0x220), then calls its virtual at +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkMovementComponent_71010d0754.h"

void fn_71010d482c(void* memory) {
    auto* self = new (memory) UnkMovementComponent_71010d0754;
    self->vtable->vf_0x18(self);
}
