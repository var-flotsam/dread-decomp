// Unit msapi::material::SAlpha: shifts the pointer members of a block by the distance between two bases.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "types.h"

struct UnkSAlphaPointers {
    u8* head[3];
    u8 pad_0x18[0x118];
    u8* tail[6];
};

void fn_71001a8c38(UnkSAlphaPointers* self, u8* from, u8* current, u8* to) {
    RebasePointer(self->head[0], from, to);
    RebasePointer(self->head[1], from, to);
    RebasePointer(self->head[2], from, to);
    RebasePointer(self->tail[0], from, to);
    RebasePointer(self->tail[1], from, to);
    RebasePointer(self->tail[2], from, to);
    RebasePointer(self->tail[3], from, to);
    RebasePointer(self->tail[4], from, to);
    RebasePointer(self->tail[5], from, to);
}
