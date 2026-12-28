// Runs fn_71002df9f4, clears +0x100, then calls virtual slot 0x50 on each child object of the array at +0xa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkChild.h"
#include "types.h"

struct UnkParent_2d5698 {
    u8 pad_0x0[0xa0];
    UnkChild** children;
    u32 count;
    u8 pad_0xac[0x54];
    u32 field_0x100;
};

void fn_71002df9f4(UnkParent_2d5698*);

void fn_71002d5698(UnkParent_2d5698* self) {
    fn_71002df9f4(self);
    u32 n = self->count;
    self->field_0x100 = 0;
    UnkChild** end = self->children + n;
    for (UnkChild** p = self->children; p != end; ++p)
        reinterpret_cast<void (*)(UnkChild*)>((*p)->vtable[0x50 / 8])(*p);
}
