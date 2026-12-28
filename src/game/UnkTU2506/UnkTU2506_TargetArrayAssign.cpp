// Unit 2506: its copy of the assignment of a fixed-capacity array of 0x48-byte targets
// (game/UnkTargetArray_l9f0c34.h; CSamusMovement's unit has the same, fn_71009f0c34): the common entries are
// assigned, the rest copied in, and the count taken over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTargetArray_l9f0c34.h"
#include "types.h"

UnkTargetArray_l9f0c34* fn_7100d4a544(UnkTargetArray_l9f0c34* self, const UnkTargetArray_l9f0c34* other) {
    if (self != other) {
        if (self->count > other->count) {
            for (u64 i = 0; i < other->count; i++)
                self->data()[i] = other->data()[i];
        } else {
            for (u64 i = 0; i < self->count; i++)
                self->data()[i] = other->data()[i];
        }
        for (u32 i = self->count; i < other->count; i++)
            self->PushBack(other->data()[i]);
        self->count = other->count;
    }
    return self;
}
