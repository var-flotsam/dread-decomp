// Unit 1501 (CSamusMovement area): erases a hit from a fixed-capacity array of collision hits, moving the later
// ones down one place; returns where the next one is.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkHitArray_l9ebbd8.h"
#include "types.h"

UnkHitEntry_l9ebbd8* fn_71009ebbd8(UnkHitArray_l9ebbd8* self, UnkHitEntry_l9ebbd8* pos) {
    self->ShiftDown(pos);
    self->Resize(self->count - 1);
    return pos;
}
