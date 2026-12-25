// Unit msapi::material::SAlpha: shifts the pointer members of a block by the distance between two bases.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSAlphaPointers {
    u8* head[3];
    u8 pad_0x18[0x118];
    u8* tail[6];
};

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71001a8c38(UnkSAlphaPointers* self, u8* oldBase, u8* current, u8* newBase) {
    for (u8*& ptr : self->head)
        if (oldBase != newBase && ptr)
            ptr = (newBase - oldBase) + ptr;
    for (u8*& ptr : self->tail)
        if (oldBase != newBase && ptr)
            ptr = (newBase - oldBase) + ptr;
}
